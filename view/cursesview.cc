export module cursesview;
import <vector>;
import <string>;
import editor;
import view;
import mode;
import key;
using std::vector;
using std::string;

export class CursesView : public View {
    Editor* editor;
    int windowHeight;
    int windowWidth;
    int savedCursorRow;
    int savedCursorCol;
    void displayText(vector<string>& lines, int cursorRow, int cursorCol);
    void displayMode(string modeText);
    void displayKeysBuffer(vector<Key>& keysBuffer);
    void saveCursorPosition();
    void restoreCursorPosition();

public:
    CursesView(Editor* editor);
    ~CursesView() override;
    void update(vector<string>& lines, int cursorRow, int cursorCol) override;
    void update(string modeText) override;
    void update(vector<Key>& keysBuffer) override;
    void displayView() override;
};
