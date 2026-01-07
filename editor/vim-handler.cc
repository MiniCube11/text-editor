export module vimhandler;
import command;
import editor;
import handler;
import position;
import <utility>;

export class VimHandler : public Handler {
    Editor* editor;
    std::pair<Position, Position> executeMotion(char value, int multiplier);
    void insertNewline(bool incrementLine);
    void deleteNextChar(int multiplier);
    void deletePreviousChar(int multiplier);
    void pasteAfter(int multiplier);
    void pasteBefore(int multiplier);
    void deleteLine(int multiplier);
    void deleteMotion(char value, int multiplier);
    void insertBackspace();
    void changeLine(int multiplier);
public:
    VimHandler(Editor* editor);
    void executeCommand(Command command, bool repeat=false) override;
};
