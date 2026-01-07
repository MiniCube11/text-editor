module newlineinsertion;
import textbuffer;
import position;

NewlineInsertion::NewlineInsertion(int row, int col, TextBuffer *textBuffer):
    row{row}, col{col}, textBuffer{textBuffer} {}

Position NewlineInsertion::undo() {
    textBuffer->joinLines(row + 1);
    return Position{row, col};
}

