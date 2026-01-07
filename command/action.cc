export module action;

export enum class Action {
    INVALID,
    INCOMPLETE,
    MOVE_UP, // k
    MOVE_RIGHT, // l
    MOVE_DOWN, // j
    MOVE_LEFT, // k
    MOVE_TO_START_OF_LINE, // 0
    MOVE_TO_START_OF_LINE_NON_WS, // ^
    MOVE_TO_END_OF_LINE, // $
    MOVE_TO_NEXT_WORD, // w
    MOVE_TO_PREVIOUS_WORD, // b
    MOVE_TO_NEXT_CHAR, // f
    MOVE_TO_PREVIOUS_CHAR, // F
    MOVE_TO_MATCHING_BRACKET, // %

    INSERT_MODE, // i
    INSERT_MODE_START_OF_LINE, // I
    NORMAL_MODE, // Esc

    INSERT_MODE_AFTER, // a
    INSERT_MODE_END_OF_LINE, // A
    INSERT_MODE_AFTER_NEWLINE, // o
    INSERT_MODE_BEFORE_NEWLINE, // O

    DELETE_NEXT_CHAR, // x
    DELETE_PREVIOUS_CHAR, // X

    YANK_LINE, // yy
    YANK_MOTION, // y[motion]
    PASTE_AFTER, // p
    PASTE_BEFORE, // P

    CHANGE_LINE, // cc
    CHANGE_MOTION, // c[motion]
    DELETE_LINE, // dd
    DELETE_MOTION, // d[motion]

    REPLACE_CHAR, // r
    SUBSTITUTE_CHAR, // s
    JOIN_LINES, // J

    UNDO, // u

    REPEAT_LAST_CHANGE, // .
    RECORD_MACRO, // q
    PLAY_MACRO, // @
    END_MACRO, // q

    INSERT_NEWLINE, // Enter
    INSERT_CHAR,
    INSERT_ESCAPE, // Esc
    INSERT_BACKSPACE, // Backspace

    WRITE_FILE, // :w
    EXIT, // :q
    WRITE_FILE_AND_EXIT, // :wq
    EXIT_WITHOUT_SAVING, // :q!
    READ_FILE, // :r
    MOVE_TO_START_OF_FILE, // :0
    MOVE_TO_END_OF_FILE, // :$
    MOVE_TO_LINE, // :[line]
};
