module mode;
import key;
import command;

void Mode::handleKey(Key key) {
    keysBuffer.push_back(key);
}
