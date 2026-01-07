export module model;

import <vector>;
import <memory>;
import <string>;
import view;
import controller;
import mode;
import key;
using std::unique_ptr;
using std::vector;
using std::string;

export class Model {
public: // for now, should be protected
    vector<unique_ptr<View>> views;
    unique_ptr<Controller> control;

    void addView(unique_ptr<View> v);
    void addController(unique_ptr<Controller> c);

public:
    virtual ~Model() = default;
    void updateViews(vector<string>& lines, int cursorRow, int cursorCol);
    void updateViews(string modeText);
    void updateViews(vector<Key>& keysBuffer);
    void displayViews();
};
