export module newlineinsertion;
import edit;
import position;
import textbuffer;

export class NewlineInsertion : public Edit {
    int row;
    int col;
    TextBuffer *textBuffer;

public:
    NewlineInsertion(int row, int col, TextBuffer *textBuffer);
    Position undo() override;
};

