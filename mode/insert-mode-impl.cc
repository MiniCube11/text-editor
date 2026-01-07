module insertmode;
import mode;
import command;
import key;
import action;

Command InsertMode::parseCommand(bool recordingMacro) {
    if (keysBuffer.empty()) {
        return Command(Action::INVALID);
    }
    Key k1 = keysBuffer[0];
    switch (k1.getType()) {
        case KeyType::ENTER:
            return Command(Action::INSERT_NEWLINE);
        case KeyType::ESCAPE:
            return Command(Action::INSERT_ESCAPE);
        case KeyType::CHAR:
            return Command(Action::INSERT_CHAR, 1, k1.getValue());
        case KeyType::BACKSPACE:
            return Command(Action::INSERT_BACKSPACE);
        default:
            return Command(Action::INVALID);
    }
}
