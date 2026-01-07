export module command;
import action;
import edit;
import position;
import <memory>;
import <vector>;
import <string>;
using std::vector;
using std::unique_ptr;
using std::string;

export class Command {
    Action action;
    int multiplier;
    char value;
    string filename;
    vector<unique_ptr<Edit>> edits;

public:
    Command(Action action, int multiplier=1, char value='\0', string filename="");
    Command(const Command&) = delete;
    Command& operator=(const Command&) = delete;
    Command(Command&&) = default;
    Command& operator=(Command&&) = default;
    
    Action getAction() const;
    int getMultiplier() const;
    char getValue() const;
    string getFilename() const;
    void setFilename(string filename);
    void addEdit(unique_ptr<Edit> edit);
    bool hasEdits() const;
    Position undo();
};
