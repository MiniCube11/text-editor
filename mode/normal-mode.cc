export module normalmode;
import mode;
import command;

export class NormalMode : public Mode {
    Command parseCharCommand(bool recordingMacro);
public:
    Command parseCommand(bool recordingMacro) override;
    ModeType getModeType() const override { return ModeType::NORMAL; }
};
