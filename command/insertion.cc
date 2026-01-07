export module insertion;
import edit;
import position;
import textbuffer;
import <string>;
using std::string;

export class Insertion : public Edit {
    Position pos;
    string text;
    TextBuffer *textBuffer;

public:
    Insertion(Position pos, string text, TextBuffer *textBuffer);
    Position undo() override;
};

