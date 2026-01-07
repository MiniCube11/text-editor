module clipboard;
import <string>;
import <vector>;

using std::string;
using std::vector;

Clipboard::Clipboard(): lines{}, linewise{false} {
    lines.push_back("");
}

vector<string> Clipboard::getLines() const {
    return lines;
}

void Clipboard::addText(const string& text) {
    lines.back() += text;
}

void Clipboard::addLine(const string& line) {
    lines.push_back(line);
}

void Clipboard::clear(bool safe) {
    lines.clear();
    if (safe) lines.push_back("");
}

bool Clipboard::isLinewise() const {
    return linewise;
}

void Clipboard::setLinewise(bool linewise) {
    this->linewise = linewise;
}
