export module editor;
import <string>;
import <vector>;
import <memory>;
import <map>;
import model;
import position;
import key;
import mode;
import textbuffer;
import motion;
import handler;
import clipboard;
import command;
import edit;
using std::vector;
using std::string;
using std::unique_ptr;
using std::map;

export class Editor;

export class Cursor : public Position {
    Editor* editor;
    bool wide;

public:
    Cursor(Editor* editor, bool wide = false);
    int getRow();
    int getCol();
    void setRow(int row);
    void setCol(int col);
    void resetCol();
    Position getPosition();
    char getCurrentChar();
    void incrementLine(int y);
    void decrementLine(int y);
    void incrementCol(int x, bool normalMode);
    void decrementCol(int x);
};

export class Editor : public Model {
    Cursor cursor;
    Clipboard clipboard;
    string filename;
    bool saved;
    bool quitProgram;
    bool recordingMacro;
    char macro;
    map<char, vector<Key>> macroMap;
    vector<Key> lastChangeKeys;
    vector<Key> lastCommandKeys;
    vector<unique_ptr<Command>> commands;
    unique_ptr<TextBuffer> textBuffer;
    unique_ptr<Mode> mode;
    unique_ptr<Motion> motion;
    unique_ptr<Handler> handler;

public:
    Editor();
    void run(string filename="");

    void insertText(Position pos, string text);
    string deleteText(Position pos, Position end);
    void splitLine(int row, int col);
    void joinLines(int row);

    void setMotion(unique_ptr<Motion> motion);
    void setHandler(unique_ptr<Handler> handler);
    void setMode(ModeType modeType);
    void setMode(unique_ptr<Mode> mode);
    
    Cursor& getCursor();
    Clipboard& getClipboard();
    TextBuffer* getTextBuffer();
    vector<string>& getLines();
    vector<Key>& getKeysBuffer();
    ModeType getMode() const;
    Motion* getMotion();
    int getLineWidth(int row) const;
    int getRows() const;
    void addCommand(unique_ptr<Command> command);
    void addEdit(unique_ptr<Edit> edit);
    void undo();
    void repeatLastChange(int multiplier);
    void recordMacro(char value);
    void playMacro(char value);
    void endMacro();
    void endCommand();
    void clearLastCommandKeys();

    void writeFile(string filename="");
    void writeFileAndExit(string filename="");
    void exitWithoutSaving();
    void exit();
    void readFile(string filename);
    void loadFile(string filename);
};
