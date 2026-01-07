module vimmotion;
import motion;
import editor;
import position;
import <string>;
import <vector>;
import <cctype>;
using std::string;
using std::vector;
using std::isalnum;
using std::isspace;

VimMotion::VimMotion(Editor* editor): editor{editor} {}

static bool isWordChar(char c) {
    return isalnum(c) || c == '_';
}

static void skipToEndOfWord(const string& line, int& col) {
    int lineWidth = static_cast<int>(line.size());
    if (col >= lineWidth) return;
    
    char c = line[col];
    if (isWordChar(c)) {
        while (col < lineWidth && isWordChar(line[col])) col++;
    } else if (!isspace(c)) {
        while (col < lineWidth) {
            if (isspace(line[col]) || isWordChar(line[col])) break;
            col++;
        }
    }
}

static void skipToStartOfWord(const string& line, int& col) {
    if (col <= 0) return;
    char c = line[col];
    if (isWordChar(c)) {
        while (col > 0 && isWordChar(line[col - 1])) col--;
    } else if (!isspace(c)) {
        while (col > 0) {
            char prevC = line[col - 1];
            if (isspace(prevC) || isWordChar(prevC)) break;
            col--;
        }
    }
}

static bool isAtWordStart(const string& line, int col) {
    if (col == 0) return true;
    if (col >= static_cast<int>(line.size())) return false;
    char c = line[col];
    char prevC = line[col - 1];
    if (isWordChar(c)) return !isWordChar(prevC);
    if (!isspace(c)) return isspace(prevC) || isWordChar(prevC);
    return false;
}

static int findFirstWordOnLine(const string& line) {
    int col = 0;
    int lineWidth = static_cast<int>(line.size());
    while (col < lineWidth && isspace(line[col])) col++;
    return col;
}

static int findLastWordOnLine(const string& line) {
    int lineWidth = static_cast<int>(line.size());
    if (lineWidth == 0) return 0;
    int col = lineWidth;
    while (col > 0 && isspace(line[col - 1])) col--;
    if (col == 0) return 0;
    col--;
    char c = line[col];
    if (isWordChar(c)) {
        while (col > 0 && isWordChar(line[col - 1])) col--;
    } else if (!isspace(c)) {
        while (col > 0) {
            char prevC = line[col - 1];
            if (isspace(prevC) || isWordChar(prevC)) break;
            col--;
        }
    }
    return col;
}

static void updateCursorPosition(int& row, int& col, Editor* editor) {
    Cursor& cursor = editor->getCursor();
    cursor.setRow(row);
    cursor.setCol(col);
    row = cursor.getRow();
    col = cursor.getCol();
}

void VimMotion::moveUp(int count) {
    editor->getCursor().decrementLine(count);
}

void VimMotion::moveRight(int count) {
    editor->getCursor().incrementCol(count, true);
}

void VimMotion::moveDown(int count) {
    editor->getCursor().incrementLine(count);
}

void VimMotion::moveLeft(int count) {
    editor->getCursor().decrementCol(count);
}

void VimMotion::moveToStartOfLine() {
    editor->getCursor().resetCol();
}

void VimMotion::moveToStartOfLineNonWS() {
    Cursor& cursor = editor->getCursor();
    string line = editor->getTextBuffer()->getLine(cursor.getRow());
    int lineWidth = line.size();
    bool nonws = false;
    int j=0;
    for (; j<lineWidth; ++j) {
        if (!isspace(line[j])) {
            nonws = true;
            break;
        }
    }
    if (!nonws) j=lineWidth;
    cursor.setCol(j);
}

void VimMotion::moveToEndOfLine(bool normalMode) {
    Cursor& cursor = editor->getCursor();
    int row = cursor.getRow();
    string& line = editor->getTextBuffer()->getLine(row);
    int lineWidth = static_cast<int>(line.size());
    cursor.setCol(lineWidth);
    if (normalMode) cursor.decrementCol(1);
}

void VimMotion::moveToNextWord(int count) {
    int currentRow = editor->getCursor().getRow();
    int currentCol = editor->getCursor().getCol();
    int totalRows = editor->getRows();
    auto& lines = editor->getTextBuffer()->getLines();
    
    for (int i = 0; i < count; ++i) {
        if (currentRow >= totalRows) {
            if (totalRows > 0) {
                currentRow = totalRows - 1;
                currentCol = static_cast<int>(lines[currentRow].size());
                updateCursorPosition(currentRow, currentCol, editor);
            }
            return;
        }
        
        string& currentLine = lines[currentRow];
        int lineWidth = static_cast<int>(currentLine.size());
        
        if (currentCol >= lineWidth) {
            currentRow++;
            if (currentRow >= totalRows) {
                if (totalRows > 0) {
                    currentRow = totalRows - 1;
                    currentCol = static_cast<int>(lines[currentRow].size());
                    updateCursorPosition(currentRow, currentCol, editor);
                }
                return;
            }
            currentCol = findFirstWordOnLine(lines[currentRow]);
            updateCursorPosition(currentRow, currentCol, editor);
            continue;
        }
        
        skipToEndOfWord(currentLine, currentCol);
        
        while (currentCol < lineWidth && isspace(currentLine[currentCol])) {
            currentCol++;
        }
        
        if (currentCol < lineWidth) {
            updateCursorPosition(currentRow, currentCol, editor);
            continue;
        }
        
        currentRow++;
        if (currentRow >= totalRows) {
            if (totalRows > 0) {
                currentRow = totalRows - 1;
                currentCol = static_cast<int>(lines[currentRow].size());
                updateCursorPosition(currentRow, currentCol, editor);
            }
            return;
        }
        
        currentCol = findFirstWordOnLine(lines[currentRow]);
        updateCursorPosition(currentRow, currentCol, editor);
    }
}

void VimMotion::moveToPreviousWord(int count) {
    int currentRow = editor->getCursor().getRow();
    int currentCol = editor->getCursor().getCol();
    auto& lines = editor->getTextBuffer()->getLines();
    
    for (int i = 0; i < count; ++i) {
        if (currentRow < 0 || (currentRow == 0 && currentCol == 0)) {
            updateCursorPosition(currentRow, currentCol, editor);
            return;
        }
        
        string& currentLine = lines[currentRow];
        int lineWidth = static_cast<int>(currentLine.size());
        
        if (currentCol < lineWidth) {
            char c = currentLine[currentCol];
            if ((isWordChar(c) || !isspace(c)) && !isAtWordStart(currentLine, currentCol)) {
                skipToStartOfWord(currentLine, currentCol);
                updateCursorPosition(currentRow, currentCol, editor);
                continue;
            }
        } else {
            currentCol = lineWidth;
        }
        
        while (currentCol > 0 && isspace(currentLine[currentCol - 1])) {
            currentCol--;
        }
        
        if (currentCol > 0) {
            currentCol--;
            skipToStartOfWord(currentLine, currentCol);
            updateCursorPosition(currentRow, currentCol, editor);
            continue;
        }
        
        currentRow--;
        if (currentRow < 0) {
            currentRow = 0;
            currentCol = 0;
            updateCursorPosition(currentRow, currentCol, editor);
            return;
        }
        
        currentCol = findLastWordOnLine(lines[currentRow]);
        updateCursorPosition(currentRow, currentCol, editor);
    }
}

void VimMotion::moveToNextChar(char c, int count) {
    int currentRow = editor->getCursor().getRow();
    int currentCol = editor->getCursor().getCol();
    string& line = editor->getTextBuffer()->getLine(currentRow);
    int lineWidth = editor->getLineWidth(currentRow);

    for (int i=0; i<count; ++i) {
        for (int j=currentCol+1; j<lineWidth; ++j) {
            if (line[j] == c) {
                currentCol = j;
                updateCursorPosition(currentRow, currentCol, editor);
                break;
            }
        }
    }
}

void VimMotion::moveToPreviousChar(char c, int count) {
    int currentRow = editor->getCursor().getRow();
    int currentCol = editor->getCursor().getCol();
    string& line = editor->getTextBuffer()->getLine(currentRow);

    for (int i=0; i<count; ++i) {
        for (int j=currentCol-1; j>=0; --j) {
            if (line[j] == c) {
                currentCol = j;
                updateCursorPosition(currentRow, currentCol, editor);
                break;
            }
        }
    }
}

void VimMotion::moveToMatchingBracket(int count) {
    vector<Position> round, square, curly;
    auto& lines = editor->getTextBuffer()->getLines();

    int cursorRow = editor->getCursor().getRow();
    int cursorCol = editor->getCursor().getCol();
    bool found = false;
    Position matching{0, 0};

    for (int i=0; i<editor->getRows(); ++i) {
        for (int j=0; j<editor->getLineWidth(i); ++j) {
            if (lines[i][j] == '(') {
                round.push_back(Position{i, j});
            } else if (lines[i][j] == '[') {
                square.push_back(Position{i, j});
            } else if (lines[i][j] == '{') {
                curly.push_back(Position{i, j});
            } else if (lines[i][j] == ')') {
                if (!round.empty()) {
                    Position left = round.back();
                    if (left.row == cursorRow && left.col == cursorCol) {
                        matching = Position{i, j};
                        found = true;
                        break;
                    } else if (i == cursorRow && j == cursorCol) {
                        matching = left;
                        found = true;
                        break;
                    }
                    round.pop_back();
                }
            } else if (lines[i][j] == ']') {
                if (!square.empty()) {
                    Position left = square.back();
                    if (left.row == cursorRow && left.col == cursorCol) {
                        matching = Position{i, j};
                        found = true;
                        break;
                    } else if (i == cursorRow && j == cursorCol) {
                        matching = left;
                        found = true;
                        break;
                    }
                    square.pop_back();
                }
            } else if (lines[i][j] == '}') {
                if (!curly.empty()) {
                    Position left = curly.back();
                    if (left.row == cursorRow && left.col == cursorCol) {
                        matching = Position{i, j};
                        found = true;
                        break;
                    } else if (i == cursorRow && j == cursorCol) {
                        matching = left;
                        found = true;
                        break;
                    }
                    curly.pop_back();
                }
            }
        }
        if (found) break;
    }

    if (found) {
        editor->getCursor().setRow(matching.row);
        editor->getCursor().setCol(matching.col);
    }
}
