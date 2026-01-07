module newlinedeletion;
import textbuffer;
import position;

NewlineDeletion::NewlineDeletion(int row, int col, TextBuffer *textBuffer):
    row{row}, col{col}, textBuffer{textBuffer} {}

Position NewlineDeletion::undo() {
    textBuffer->splitLine(row - 1, col);
    return Position{row, col};
}

