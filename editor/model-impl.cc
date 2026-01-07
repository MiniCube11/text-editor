module model;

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

void Model::addView(unique_ptr<View> v) {
    views.push_back(std::move(v));
}

void Model::addController(unique_ptr<Controller> c) {
    control = std::move(c);
}

void Model::updateViews(vector<string>& lines, int cursorRow, int cursorCol) {
    for (auto& view : views) {
        view->update(lines, cursorRow, cursorCol);
    }
}

void Model::updateViews(string modeText) {
    for (auto& view : views) {
        view->update(modeText);
    }
}

void Model::updateViews(vector<Key>& keysBuffer) {
    for (auto& view : views) {
        view->update(keysBuffer);
    }
}

void Model::displayViews() {
    for (auto& view : views) {
        view->displayView();
    }
}
