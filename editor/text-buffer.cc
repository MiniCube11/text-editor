export module textbuffer;
import <string>;
import <vector>;
import position;
using std::vector;
using std::string;

export class TextBuffer {
    vector<string> lines;

public:
    TextBuffer();
    
    vector<string>& getLines();
    const vector<string>& getLines() const;
    string& getLine(int row);
    const string& getLine(int row) const;
    int getLineWidth(int row) const;
    int getRows() const;
    
    void insertText(Position pos, const string& text);
    string deleteText(Position pos, Position end);
    void splitLine(int row, int col);
    void joinLines(int row);
    
    void addLine(const string& line);
    void insertLine(int row, const string& line);
    void removeLine(int row);
};

