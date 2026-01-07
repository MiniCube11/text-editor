export module motion;

export class Motion {
public:
    virtual void moveUp(int count) = 0;
    virtual void moveRight(int count) = 0;
    virtual void moveDown(int count) = 0;
    virtual void moveLeft(int count) = 0;
    virtual void moveToStartOfLine() = 0;
    virtual void moveToStartOfLineNonWS() = 0;
    virtual void moveToEndOfLine(bool normalMode) = 0;
    virtual void moveToNextWord(int count) = 0;
    virtual void moveToPreviousWord(int count) = 0;
    virtual void moveToNextChar(char c, int count) = 0;
    virtual void moveToPreviousChar(char c, int count) = 0;
    virtual void moveToMatchingBracket(int count) = 0;
};
