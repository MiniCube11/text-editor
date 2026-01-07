module textbuffer;
import <string>;
import <vector>;
import position;
using std::vector;
using std::string;

TextBuffer::TextBuffer() {
    lines.push_back("");
}

vector<string>& TextBuffer::getLines() {
    return lines;
}

const vector<string>& TextBuffer::getLines() const {
    return lines;
}

string& TextBuffer::getLine(int row) {
    return lines[row];
}

const string& TextBuffer::getLine(int row) const {
    return lines[row];
}

int TextBuffer::getLineWidth(int row) const {
    if (row < 0 || static_cast<size_t>(row) >= lines.size()) {
        return 0;
    }
    return static_cast<int>(lines[row].size());
}

int TextBuffer::getRows() const {
    return static_cast<int>(lines.size());
}

void TextBuffer::insertText(Position pos, const string& text) {
    if (pos.row < 0 || static_cast<size_t>(pos.row) >= lines.size()) {
        return;
    }
    string& line = lines[pos.row];
    if (pos.col < 0 || static_cast<size_t>(pos.col) > line.size()) {
        return;
    }
    line.insert(pos.col, text);
}

// no multiline delete
string TextBuffer::deleteText(Position pos, Position end) {
    if (pos.row < 0 || static_cast<size_t>(pos.row) >= lines.size()) {
        return "";
    }
    if (pos.row != end.row) {
        return "";
    }
    string& line = lines[pos.row];
    if (pos.col < 0 || static_cast<size_t>(pos.col) >= line.size()) {
        return "";
    }
    int deleteLength = end.col - pos.col;
    if (deleteLength > 0 && static_cast<size_t>(pos.col + deleteLength) <= line.size()) {
        string deleted = line.substr(pos.col, deleteLength);
        line.erase(pos.col, deleteLength);
        return deleted;
    }
    return "";
}

void TextBuffer::splitLine(int row, int col) {
    if (row < 0 || static_cast<size_t>(row) >= lines.size()) {
        return;
    }
    string& currentLine = lines[row];
    int lineWidth = static_cast<int>(currentLine.size());
    
    string newLineContent;
    if (col < lineWidth) {
        newLineContent = currentLine.substr(col);
        currentLine.erase(col);
    }
    lines.insert(lines.begin() + row + 1, newLineContent);
}

void TextBuffer::addLine(const string& line) {
    lines.push_back(line);
}

void TextBuffer::insertLine(int row, const string& line) {
    if (row < 0) {
        lines.insert(lines.begin(), line);
    } else if (static_cast<size_t>(row) >= lines.size()) {
        lines.push_back(line);
    } else {
        lines.insert(lines.begin() + row, line);
    }
}

void TextBuffer::removeLine(int row) {
    if (row >= 0 && static_cast<size_t>(row) < lines.size()) {
        lines.erase(lines.begin() + row);
    }
}

void TextBuffer::joinLines(int row) {
    if (row <= 0 || static_cast<size_t>(row) >= lines.size()) {
        return;
    }
    lines[row - 1] += lines[row];
    lines.erase(lines.begin() + row);
}
