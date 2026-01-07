export module view;
import <vector>;
import <string>;
import key;

using std::vector;
using std::string;

export class View {
public:
    virtual ~View() = default;
    virtual void update(vector<string>& lines, int cursorRow, int cursorCol) = 0;
    virtual void update(string modeText) = 0;
    virtual void update(vector<Key>& keysBuffer) = 0;
    virtual void displayView() = 0;
};
