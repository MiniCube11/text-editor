module command;
import <memory>;
import <string>;
import action;
import edit;

using std::unique_ptr;
using std::string;

Command::Command(Action action, int multiplier, char value, string filename): action{action}, multiplier{multiplier}, value{value}, filename{filename} {}

Action Command::getAction() const { return action; }
int Command::getMultiplier() const { return multiplier; }
char Command::getValue() const { return value; }

void Command::addEdit(unique_ptr<Edit> edit) {
    edits.push_back(std::move(edit));
}

bool Command::hasEdits() const { return !edits.empty(); }

Position Command::undo() {
    Position pos{-1, -1};
    // undo in reverse order
    for (int i=edits.size()-1; i>=0; --i)
        pos = edits[i]->undo();
    return pos;
}

string Command::getFilename() const { return filename; }
void Command::setFilename(string filename) { this->filename = filename; }
