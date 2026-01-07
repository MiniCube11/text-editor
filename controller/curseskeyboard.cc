export module curseskeyboard;
import <map>;
import controller;
import key;

using std::map;

export class CursesKeyboard : public Controller {
    map<int, KeyType> keyMap;
    
public:
    CursesKeyboard();
    Key getKey() override;
    ~CursesKeyboard() override;
};
