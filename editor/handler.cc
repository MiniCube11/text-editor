export module handler;
import command;

export class Handler {
public:
    virtual void executeCommand(Command command, bool repeat=false) = 0;
};
