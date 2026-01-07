module deletion;
import textbuffer;
import position;
import <string>;

using std::string;

Deletion::Deletion(Position pos, string text, TextBuffer *textBuffer):
    pos{pos}, text{text}, textBuffer{textBuffer} {}

Position Deletion::undo() {
    textBuffer->insertText(pos, text);
    return pos;
}

