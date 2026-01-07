module cursesview;
import <vector>;
import <string>;
import editor;
import mode;
import key;

#include <ncurses.h>

using std::vector;
using std::string;

CursesView::CursesView(Editor* editor): editor(editor) {
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    getmaxyx(stdscr, windowHeight, windowWidth);
}

CursesView::~CursesView() {
    endwin();
}

void CursesView::saveCursorPosition() {
    getyx(stdscr, savedCursorRow, savedCursorCol);
}

void CursesView::restoreCursorPosition() {
    move(savedCursorRow, savedCursorCol);
}

void CursesView::displayText(vector<string>& lines, int cursorRow, int cursorCol) {
    int displayRow = 0;
    int displayCol = 0;
    int cursorDisplayRow = 10;
    int cursorDisplayCol = 10;
    // just to make it obvious that cursor is not displayed

    int totalRows = lines.size();
    
    for (int i=0; i<totalRows; ++i) {
        string line = lines[i];
        int lineWidth = line.size();
        for (int j=0; j<lineWidth; ++j) {
            mvwaddch(stdscr, displayRow, displayCol, line[j]);
            if (i == cursorRow && j == cursorCol) {
                cursorDisplayRow = displayRow;
                cursorDisplayCol = displayCol;
            }   
            ++displayCol;
            if (j != lineWidth - 1 && displayCol >= windowWidth) {
                ++displayRow;
                displayCol = 0;
            }
        }
        for (int k=displayCol; k<windowWidth; ++k) {
            mvwaddch(stdscr, displayRow, k, ' ');
        }
        if (i == cursorRow && lineWidth == 0) {
            cursorDisplayRow = displayRow;
            cursorDisplayCol = 0;
        } else if (i == cursorRow && cursorCol == lineWidth) {
            cursorDisplayRow = displayRow;
            cursorDisplayCol = displayCol;
        }
        ++displayRow;
        displayCol = 0;
    }
    for (int i=displayRow; i<windowHeight - 1; ++i) {
        for (int j=0; j<windowWidth; ++j) {
            if (j == 0) mvwaddch(stdscr, i, j, '~');
            else mvwaddch(stdscr, i, j, ' ');
        }
    }
    move(cursorDisplayRow, cursorDisplayCol);
}

void CursesView::displayMode(string modeText) {
    for (int j=0; j<windowWidth - 20; ++j) {
        mvwaddch(stdscr, windowHeight - 1, j, ' ');
    }
    mvwaddstr(stdscr, windowHeight - 1, 0, modeText.c_str());
}

void CursesView::displayKeysBuffer(vector<Key>& keysBuffer) {
    saveCursorPosition();
    for (int j=0; j<12; ++j) {
        mvwaddch(stdscr, windowHeight - 1, windowWidth - 15 + j, ' ');
    }
    char c1 = keysBuffer.size() > 0 ? keysBuffer[0].getValue() : '\0';
    if (c1 == ':') {
        for (int j=0; j<windowWidth - 20; ++j) {
            mvwaddch(stdscr, windowHeight - 1, j, ' ');
        }
    }
    int j=0;
    for (Key key : keysBuffer) {
        mvwaddch(stdscr, windowHeight - 1, c1 == ':' ? j : windowWidth - 15 + j, key.getValue());
        ++j;
    }
    restoreCursorPosition();
}

void CursesView::displayView() {
    vector<Key>& keysBuffer = editor->getKeysBuffer();
    vector<string>& lines = editor->getLines();
    Cursor& cursor = editor->getCursor();
    int cursorRow = cursor.getRow();
    int cursorCol = cursor.getCol();

    ModeType modeType = editor->getMode();
    string modeText = (modeType == ModeType::INSERT) ? "-- INSERT --" : "             ";
    displayMode(modeText);
    displayText(lines, cursorRow, cursorCol);
    displayKeysBuffer(keysBuffer);
    refresh();
}

void CursesView::update(vector<string>& lines, int cursorRow, int cursorCol) {
    displayText(lines, cursorRow, cursorCol);
    refresh();
}

void CursesView::update(string modeText) {
    saveCursorPosition();
    displayMode(modeText);
    restoreCursorPosition();
    refresh();
}

void CursesView::update(vector<Key>& keysBuffer) {
    displayKeysBuffer(keysBuffer);
    refresh();
}
