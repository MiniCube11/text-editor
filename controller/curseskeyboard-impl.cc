module curseskeyboard;
import <clocale>;
import <map>;
import key;
using std::map;

#include <ncurses.h>

CursesKeyboard::CursesKeyboard() {
    setlocale(LC_ALL, "");
    keyMap[KEY_UP] = KeyType::ARROW_UP;
    keyMap[KEY_DOWN] = KeyType::ARROW_DOWN;
    keyMap[KEY_LEFT] = KeyType::ARROW_LEFT;
    keyMap[KEY_RIGHT] = KeyType::ARROW_RIGHT;
    keyMap[27] = KeyType::ESCAPE;
    keyMap[KEY_ENTER] = KeyType::ENTER;
    keyMap['\n'] = KeyType::ENTER;
    keyMap['\r'] = KeyType::ENTER;
    keyMap[KEY_BACKSPACE] = KeyType::BACKSPACE;
}

Key CursesKeyboard::getKey() {
    int ch;
    while ((ch = getch()) == ERR) {}
    if (keyMap.find(ch) != keyMap.end()) {
        return Key(keyMap[ch], static_cast<char>(ch));
    } else if (ch <= 255) {
        return Key(KeyType::CHAR, static_cast<char>(ch));
    } else {
        return Key(KeyType::INVALID);
    }
}

CursesKeyboard::~CursesKeyboard() = default;
