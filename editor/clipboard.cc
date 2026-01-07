export module clipboard;
import <string>;
import <vector>;

using std::string;
using std::vector;

export class Clipboard {
    vector<string> lines;
    bool linewise;

public:
    Clipboard();
    vector<string> getLines() const;
    void addText(const string& text);
    void addLine(const string& line);
    void clear(bool safe=true);
    bool isLinewise() const;
    void setLinewise(bool linewise);
};
