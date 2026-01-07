export module newlinedeletion;
import edit;
import position;
import textbuffer;

export class NewlineDeletion : public Edit {
    int row;
    int col;
    TextBuffer *textBuffer;

public:
    NewlineDeletion(int row, int col, TextBuffer *textBuffer);
    Position undo() override;
};

