module insertion;
import textbuffer;
import position;
import <string>;

using std::string;

Insertion::Insertion(Position pos, string text, TextBuffer *textBuffer):
    pos{pos}, text{text}, textBuffer{textBuffer} {}

Position Insertion::undo() {
    int length = text.size();
    Position end = Position{pos.row, pos.col + length};
    textBuffer->deleteText(pos, end);
    return pos;
}

