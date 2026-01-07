export module mode;
import key;
import <vector>;
import command;
using std::vector;

export enum class ModeType {
    NORMAL,
    INSERT,
    REPLACE,
};

export class Mode {
protected:
    vector<Key> keysBuffer;
public:
    void handleKey(Key key);
    virtual Command parseCommand(bool recordingMacro) = 0;
    virtual ModeType getModeType() const = 0;
    vector<Key>& getKeysBuffer() { return keysBuffer; }
    void clearKeysBuffer() { keysBuffer.clear(); }
};
