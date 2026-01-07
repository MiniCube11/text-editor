module normalmode;
import mode;
import command;
import key;
import action;
import <set>;
import <string>;

using std::set;
using std::string;

bool isMotion(char c) {
    set<char> motions = {'h', 'j', 'k', 'l', '0', '^', '$', 'w', 'b', 'f', 'F', '%'};
    return motions.find(c) != motions.end();
}

Command NormalMode::parseCharCommand(bool recordingMacro) {
    int bufferLength = keysBuffer.size();
    
    // handle multiplier
    int multiplier = 1;
    char c1 = keysBuffer[0].getValue(), c2;
    if ('1' <= c1 && c1 <= '9') {
        multiplier = c1 - '1' + 1;
        int i=1;
        for (; i<bufferLength; ++i) {
            c1 = keysBuffer[i].getValue();
            if ('0' <= c1 && c1 <= '9') {
                multiplier *= 10;
                multiplier += c1 - '0';
            } else {
                break;
            }
        }
        // i = last multiplier index + 1
        if (i == bufferLength) return Command(Action::INCOMPLETE);
        c1 = keysBuffer[i].getValue();
        c2 = (i + 1 < bufferLength) ? keysBuffer[i+1].getValue() : '\0';
    } else {
        c2 = (bufferLength >= 2) ? keysBuffer[1].getValue() : '\0';
    }

    switch (c1) {
        case 'i':
            return Command(Action::INSERT_MODE, multiplier);
        case 'I':
            return Command(Action::INSERT_MODE_START_OF_LINE, multiplier);
        case 'h':
            return Command(Action::MOVE_LEFT, multiplier);
        case 'j':
            return Command(Action::MOVE_DOWN, multiplier);
        case 'k':
            return Command(Action::MOVE_UP, multiplier);
        case 'l':
            return Command(Action::MOVE_RIGHT, multiplier);
        case '0':
            return Command(Action::MOVE_TO_START_OF_LINE);
        case '^':
            return Command(Action::MOVE_TO_START_OF_LINE_NON_WS);
        case '$':
            return Command(Action::MOVE_TO_END_OF_LINE);
        case 'w':
            return Command(Action::MOVE_TO_NEXT_WORD, multiplier);
        case 'b':
            return Command(Action::MOVE_TO_PREVIOUS_WORD, multiplier);
        case 'f':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            return Command(Action::MOVE_TO_NEXT_CHAR, multiplier, c2);
        case 'F':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            return Command(Action::MOVE_TO_PREVIOUS_CHAR, multiplier, c2);
        case '%':
            return Command(Action::MOVE_TO_MATCHING_BRACKET, multiplier);
        case 'a':
            return Command(Action::INSERT_MODE_AFTER, multiplier);
        case 'A':
            return Command(Action::INSERT_MODE_END_OF_LINE, multiplier);
        case 'o':
            return Command(Action::INSERT_MODE_AFTER_NEWLINE, multiplier);
        case 'O':
            return Command(Action::INSERT_MODE_BEFORE_NEWLINE, multiplier);
        case 'x':
            return Command(Action::DELETE_NEXT_CHAR, multiplier);
        case 'X':
            return Command(Action::DELETE_PREVIOUS_CHAR, multiplier);
        case 'y':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            if (isMotion(c2)) return Command(Action::YANK_MOTION, multiplier, c2);
            if (c2 == 'y') return Command(Action::YANK_LINE, multiplier);
            return Command(Action::INVALID);
        case 'p':
            return Command(Action::PASTE_AFTER, multiplier);
        case 'P':
            return Command(Action::PASTE_BEFORE, multiplier);
        case 'c':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            if (isMotion(c2)) return Command(Action::CHANGE_MOTION, multiplier, c2);
            if (c2 == 'c') return Command(Action::CHANGE_LINE, multiplier);
            return Command(Action::INVALID);
        case 'S':
            return Command(Action::CHANGE_LINE, multiplier);
        case 'd':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            if (isMotion(c2)) return Command(Action::DELETE_MOTION, multiplier, c2);
            if (c2 == 'd') return Command(Action::DELETE_LINE, multiplier);
            return Command(Action::INVALID);
        case 'r':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            return Command(Action::REPLACE_CHAR, multiplier, c2);
        case 's':
            return Command(Action::SUBSTITUTE_CHAR, multiplier);
        case 'J':
            return Command(Action::JOIN_LINES, multiplier);
        case 'u':
            return Command(Action::UNDO, multiplier);
        case '.':
            return Command(Action::REPEAT_LAST_CHANGE, multiplier);
        case 'q':
            if (recordingMacro) return Command(Action::END_MACRO);
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            return Command(Action::RECORD_MACRO, multiplier, c2);
        case '@':
            if (c2 == '\0') return Command(Action::INCOMPLETE);
            return Command(Action::PLAY_MACRO, multiplier, c2);
        case ':': {
            // assume valid command, no error checking done
            for (int i=1; i<bufferLength; ++i) {
                if (keysBuffer[i].getType() == KeyType::ESCAPE)
                    return Command(Action::INVALID, 1, '\0', "ex_esc");
            }
            if (keysBuffer[bufferLength - 1].getType() != KeyType::ENTER)
                return Command(Action::INCOMPLETE);
            // string from rest of keysBuffer
            // assume there's space between command and filename
            string filename = "";
            for (int i=3; i<bufferLength - 1; ++i) {
                filename += keysBuffer[i].getValue();
            }
            char c3 = (bufferLength >= 3) ? keysBuffer[2].getValue() : '\0';
            if (c2 == 'w') {
                if (c3 == 'q') return Command(Action::WRITE_FILE_AND_EXIT, 1, '\0', filename);
                return Command(Action::WRITE_FILE, 1, '\0', filename);
            }
            if (c2 == 'q') {
                if (c3 == '!') return Command(Action::EXIT_WITHOUT_SAVING);
                return Command(Action::EXIT);
            }
            if (c2 == 'r') return Command(Action::READ_FILE, 1, '\0', filename);
            if (c2 == '0') return Command(Action::MOVE_TO_START_OF_FILE);
            if (c2 == '$') return Command(Action::MOVE_TO_END_OF_FILE);
            if ('1' <= c2 && c2 <= '9') {
                string lineNum = string(1, c2);
                if (c3 != '\0' && c3 != ' ') lineNum += c3;
                lineNum += filename;
                return Command(Action::MOVE_TO_LINE, 1, '\0', lineNum);
            }
            return Command(Action::INVALID);
        }
        default:
            return Command(Action::INVALID);
    }
}

Command NormalMode::parseCommand(bool recordingMacro) {
    if (keysBuffer.empty()) {
        return Command(Action::INVALID);
    }
    switch (keysBuffer[0].getType()) {
        case KeyType::ESCAPE:
            keysBuffer.clear();
            return Command(Action::INVALID);
        case KeyType::CHAR:
            return parseCharCommand(recordingMacro);
        default:
            return Command(Action::INVALID);
    }
}
