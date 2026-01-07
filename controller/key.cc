export module key;

export enum class KeyType {
    CHAR,
    ARROW_UP,
    ARROW_DOWN,
    ARROW_LEFT,
    ARROW_RIGHT,
    ESCAPE,
    ENTER,
    BACKSPACE,
    INVALID,
};

export class Key {
    KeyType type;
    char value;

public:
    Key(KeyType type, char value = '\0'): type{type}, value{value} {}
    KeyType getType() const { return type; }
    char getValue() const { return value; }
};
