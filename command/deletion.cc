export module deletion;
import edit;
import position;
import textbuffer;
import <string>;
using std::string;

export class Deletion : public Edit {
    Position pos;
    string text;
    TextBuffer *textBuffer;

public:
    Deletion(Position pos, string text, TextBuffer *textBuffer);
    Position undo() override;
};

