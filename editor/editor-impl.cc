module editor;
import position;
import key;
import mode;
import normalmode;
import insertmode;
import command;
import textbuffer;
import edit;
import insertion;
import deletion;
import newlineinsertion;
import newlinedeletion;
import <string>;
import <iostream>;
import <memory>;
import <cctype>;
import <fstream>;
using std::vector;
using std::string;
using std::cout;
using std::endl;
using std::make_unique;
using std::unique_ptr;
using std::isspace;
using std::isalnum;
using std::ifstream;
using std::ofstream;
using std::getline;

Editor::Editor(): cursor{this}, clipboard{}, saved{true}, quitProgram{false},
recordingMacro{false}, macro{'\0'}, textBuffer{make_unique<TextBuffer>()} {
    setMode(ModeType::NORMAL);
}

void Editor::run(string filename) {
    displayViews();
    if (!filename.empty()) {
        loadFile(filename);
    }
    while (!quitProgram) {
        Key key = control->getKey();
        mode->handleKey(key);
        if (recordingMacro) {
            macroMap[macro].push_back(key);
        }
        // if end macro, will pop last key
        lastCommandKeys.push_back(key);
        Command command = mode->parseCommand(recordingMacro);
        handler->executeCommand(std::move(command));
    }
}

// for edit,
// need to keep track of current command in editor
// addEdit
// completeCommand when command is done (escape from insert mode)

// assume cursor is at start of text
void Editor::insertText(Position pos, string text) {
    textBuffer->insertText(pos, text);
    addEdit(make_unique<Insertion>(pos, text, textBuffer.get()));
    cursor.incrementCol(static_cast<int>(text.length()), false);
    saved = false;
    updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());
}

string Editor::deleteText(Position pos, Position end) {
    string deleted = textBuffer->deleteText(pos, end);
    addEdit(make_unique<Deletion>(pos, deleted, textBuffer.get()));
    saved = false;
    // do we need to decrement cursor?
    updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());
    return deleted;
}

void Editor::splitLine(int row, int col) {
    textBuffer->splitLine(row, col);
    addEdit(make_unique<NewlineInsertion>(row, col, textBuffer.get()));
    saved = false;
    updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());
}

void Editor::joinLines(int row) {
    int col = textBuffer->getLineWidth(row - 1);
    textBuffer->joinLines(row);
    addEdit(make_unique<NewlineDeletion>(row, col, textBuffer.get()));
    saved = false;
    updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());
}

void Editor::setMotion(unique_ptr<Motion> motion) {
    this->motion = std::move(motion);
}

void Editor::setMode(ModeType modeType) {
    switch (modeType) {
        case ModeType::NORMAL:
            this->mode = make_unique<NormalMode>();
            break;
        case ModeType::INSERT:
            this->mode = make_unique<InsertMode>();
            break;
    }
    string modeText = "";
    if (modeType == ModeType::INSERT) {
        modeText = "-- INSERT --";
    }
    if (recordingMacro)
        modeText += "recording @" + string(1, macro);
    updateViews(modeText);
}

void Editor::setMode(unique_ptr<Mode> mode) {
    this->mode = std::move(mode);
    ModeType modeType = this->mode->getModeType();
    string modeText = "";
    if (modeType == ModeType::INSERT) {
        modeText = "-- INSERT --";
    }
    if (recordingMacro)
        modeText += "recording @" + string(1, macro);
    updateViews(modeText);
}

void Editor::setHandler(unique_ptr<Handler> handler) {
    this->handler = std::move(handler);
}

vector<string>& Editor::getLines() {
    return textBuffer->getLines();
}

Cursor& Editor::getCursor() {
    return cursor;
}

Clipboard& Editor::getClipboard() {
    return clipboard;
}

TextBuffer* Editor::getTextBuffer() {
    return textBuffer.get();
}

vector<Key>& Editor::getKeysBuffer() {
    return mode->getKeysBuffer();
}

ModeType Editor::getMode() const {
    return mode->getModeType();
}

Motion* Editor::getMotion() {
    return motion.get();
}

int Editor::getLineWidth(int row) const {
    return textBuffer->getLineWidth(row);
}

int Editor::getRows() const {
    return textBuffer->getRows();
}

void Editor::addCommand(unique_ptr<Command> command) {
    endCommand();
    commands.push_back(std::move(command));
}

void Editor::addEdit(unique_ptr<Edit> edit) {
    commands.back()->addEdit(std::move(edit));
}

void Editor::undo() {
    if (!commands.empty()) {
        Position pos = commands.back()->undo();
        commands.pop_back();
        if (pos.row == -1) {
            undo();
        } else {
            cursor.setRow(pos.row);
            cursor.setCol(pos.col);
            saved = false;
            updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());
        }
    }
}

void Editor::recordMacro(char value) {
    macro = value;
    recordingMacro = true;
    updateViews("recording @" + string(1, value));
}

void Editor::playMacro(char value) {
    vector<Key> keys = macroMap[value];
    mode->clearKeysBuffer();
    for (const Key& key : keys) {
        mode->handleKey(key);
        Command command = mode->parseCommand(false);
        handler->executeCommand(std::move(command));
    }
}

void Editor::endMacro() {
    recordingMacro = false;
    macroMap[macro].pop_back();
    macro = '\0';
    updateViews("");
}

void Editor::clearLastCommandKeys() {
    lastCommandKeys.clear();
}

void Editor::endCommand() {
    // copy last command keys to last change keys, if it has edits
    if (!commands.empty() && commands.back()->hasEdits() && !lastCommandKeys.empty()) {
        lastChangeKeys.clear();
        for (const Key& key : lastCommandKeys) {
            lastChangeKeys.push_back(key);
            // std::cout << key.getValue() << std::endl;
        }
        lastCommandKeys.clear();
    }
}
void Editor::repeatLastChange(int multiplier) {
    lastCommandKeys.pop_back();
    endCommand();
    // save and restore lastCommandKeys to prevent replayed keys from being recorded
    vector<Key> savedLastCommandKeys = lastCommandKeys;
    for (int i = 0; i < multiplier; ++i) {
        mode->clearKeysBuffer();
        for (const Key& key : lastChangeKeys) {
            mode->handleKey(key);
            Command command = mode->parseCommand(false);
            handler->executeCommand(std::move(command));
        }
    }
    lastCommandKeys = savedLastCommandKeys;
}

// error checking? bounds checking?

void Editor::writeFile(string filename) {
    if (filename.empty()) {
        filename = this->filename;
        if (filename.empty()) {
            updateViews("No file name provided");
            return;
        }
    }

    // assume can open file
    ofstream file(filename);
    for (const string& line : textBuffer->getLines()) {
        file << line << endl;
    }
    file.close();
    saved = true;

    if (this->filename.empty()) {
        this->filename = filename;
    }

    updateViews("'" + filename + "' written");
}

void Editor::exitWithoutSaving() {
    quitProgram = true;
}

void Editor::exit() {
    if (!saved) {
        updateViews("No write since last change (add ! to override)");
        return;
    }
    quitProgram = true;
}

void Editor::readFile(string filename) {
    if (filename == "") {
        updateViews("No file name provided");
        return;
    }

    ifstream file(filename);

    if (!file.is_open()) {
        updateViews("Could not open file '" + filename + "'");
        return;
    }

    string line;
    // create command
    motion->moveToEndOfLine(false);
    while (getline(file, line)) {
        splitLine(cursor.getRow(), cursor.getCol());
        cursor.incrementLine(1);
        cursor.resetCol();
        insertText(cursor.getPosition(), line);
    }
    cursor.resetCol();
    file.close();
    updateViews(string("'") + filename + "'");
    updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());
}

void Editor::loadFile(string filename) {
    bool newFile = false;
    ifstream file(filename);

    if (!file.is_open()) {
        newFile = true;
        
        ofstream newFile(filename);
        newFile.close();
        
        file.close();
        file.open(filename);
    }

    this->filename = filename;
    textBuffer->getLines().clear();

    string line;
    while (getline(file, line)) {
        textBuffer->addLine(line);
    }
    file.close();

    if (newFile) {
        textBuffer->addLine("");
    }

    updateViews(string("'") + filename + "'" + (newFile ? " [New File]" : ""));
    updateViews(textBuffer->getLines(), cursor.getRow(), cursor.getCol());

    saved = true;
}
