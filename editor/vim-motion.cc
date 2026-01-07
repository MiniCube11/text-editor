export module vimmotion;
import motion;
import editor;

export class VimMotion : public Motion {
    Editor* editor;
public:
    VimMotion(Editor* editor);
    void moveUp(int count) override;
    void moveRight(int count) override;
    void moveDown(int count) override;
    void moveLeft(int count) override;
    void moveToStartOfLine() override;
    void moveToStartOfLineNonWS() override;
    void moveToEndOfLine(bool normalMode) override;
    void moveToNextWord(int count) override;
    void moveToPreviousWord(int count) override;
    void moveToNextChar(char c, int count) override;
    void moveToPreviousChar(char c, int count) override;
    void moveToMatchingBracket(int count) override;
};
