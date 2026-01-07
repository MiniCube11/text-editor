export module insertmode;
import mode;
import command;

export class InsertMode : public Mode {
public:
    Command parseCommand(bool recordingMacro) override;
    ModeType getModeType() const override { return ModeType::INSERT; }
};
