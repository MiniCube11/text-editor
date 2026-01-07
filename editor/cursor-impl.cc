module editor;
import <vector>;
import <string>;

// note on cursor:
// if in insert mode, cursor can be moved to end of line
// if in normal mode, cursor can be moved to end of line - 1

Cursor::Cursor(Editor* editor, bool wide): editor{editor}, wide{wide} {
    row = 0;
    col = 0;
}

char Cursor::getCurrentChar() {
    auto& lines = editor->getLines();
    if (row < 0 || static_cast<size_t>(row) >= lines.size()) {
        return '\0';
    }
    const std::string& currentLine = lines[row];
    if (col < 0 || static_cast<size_t>(col) >= currentLine.length()) {
        return '\0';
    }
    return currentLine[col];
}

int Cursor::getRow() {
    return row;
}

int Cursor::getCol() {
    int rowWidth = editor->getLineWidth(row);
    if (rowWidth == 0) return 0;
    if (col > rowWidth) return rowWidth;
    return col;
}

// bound checking?
void Cursor::setRow(int row) {
    this->row = row;
}

void Cursor::setCol(int col) {
    this->col = col;
}

void Cursor::resetCol() {
    col = 0;
}

Position Cursor::getPosition() {
    return Position{getRow(), getCol()};
}

void Cursor::incrementLine(int y) {
    int totalRows = editor->getRows();
    if (row == totalRows) return;
    row += y;
    if (row >= totalRows) row = totalRows - 1;
}

void Cursor::decrementLine(int y) {
    if (row == 0) return;
    row -= y;
    if (row < 0) row = 0;
}

void Cursor::incrementCol(int x, bool normalMode=false) {
    int rowWidth = editor->getLineWidth(row);
    if (rowWidth == 0) return;
    if (col > rowWidth) col = rowWidth;
    col += x;
    if (col > rowWidth) col = rowWidth;
    if (normalMode && col == rowWidth) col--;
}

void Cursor::decrementCol(int x) {
    int rowWidth = editor->getLineWidth(row);
    if (rowWidth == 0) return;
    if (col > rowWidth) col = rowWidth;
    if (col == 0) return;
    col -= x;
    if (col < 0) col = 0;
}
