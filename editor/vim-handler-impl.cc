module vimhandler;
import command;
import action;
import motion;
import editor;
import mode;
import position;
import clipboard;
import <string>;
import <memory>;
import <vector>;
import <utility>;
import <iostream>;

using std::vector;
using std::string;
using std::stoi;
using std::unique_ptr;
using std::make_unique;
using std::pair;
using std::swap;
using std::make_pair;

VimHandler::VimHandler(Editor* editor): editor{editor} {}

void VimHandler::executeCommand(Command command, bool repeat) {
    bool invalid = false;
    bool endCommand = true;
    Motion* motion = editor->getMotion();
    char value = command.getValue();
    int multiplier = command.getMultiplier();
    Cursor& cursor = editor->getCursor();
    Clipboard& clipboard = editor->getClipboard();
    int totalRows = editor->getRows();

    switch (command.getAction()) {
        case Action::INVALID:
            invalid = true;
            if (command.getFilename() == "ex_esc") {
                editor->updateViews("");
            }
            editor->getKeysBuffer().clear();
            editor->updateViews(editor->getKeysBuffer());
            break;
        case Action::INCOMPLETE:
            invalid = true;
            editor->updateViews(editor->getKeysBuffer());
            break;
        case Action::MOVE_UP:
            motion->moveUp(multiplier);
            break;
        case Action::MOVE_RIGHT:
            motion->moveRight(multiplier);
            break;
        case Action::MOVE_DOWN:
            motion->moveDown(multiplier);
            break;
        case Action::MOVE_LEFT:
            motion->moveLeft(multiplier);
            break;
        case Action::MOVE_TO_START_OF_LINE:
            motion->moveToStartOfLine();
            break;
        case Action::MOVE_TO_START_OF_LINE_NON_WS:
            motion->moveToStartOfLineNonWS();
            break;
        case Action::MOVE_TO_END_OF_LINE:
            motion->moveToEndOfLine(true);
            break;
        case Action::MOVE_TO_NEXT_WORD:
            motion->moveToNextWord(multiplier);
            break;
        case Action::MOVE_TO_PREVIOUS_WORD:
            motion->moveToPreviousWord(multiplier);
            break;
        case Action::MOVE_TO_NEXT_CHAR:
            motion->moveToNextChar(value, multiplier);
            break;
        case Action::MOVE_TO_PREVIOUS_CHAR:
            motion->moveToPreviousChar(value, multiplier);
            break;
        case Action::MOVE_TO_MATCHING_BRACKET:
            motion->moveToMatchingBracket(multiplier);
            break;

        case Action::INSERT_MODE:
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        case Action::INSERT_MODE_START_OF_LINE:
            motion->moveToStartOfLineNonWS();
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        case Action::NORMAL_MODE:
            editor->setMode(ModeType::NORMAL);
            break;

        case Action::INSERT_MODE_AFTER:
            editor->getCursor().incrementCol(1, false);
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        case Action::INSERT_MODE_END_OF_LINE:
            motion->moveToEndOfLine(false);
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        case Action::INSERT_MODE_AFTER_NEWLINE:
            motion->moveToEndOfLine(false);
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->setMode(ModeType::INSERT);
            insertNewline(true);
            endCommand = false;
            break;
        case Action::INSERT_MODE_BEFORE_NEWLINE:
            motion->moveToStartOfLine();
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->setMode(ModeType::INSERT);
            insertNewline(false);
            endCommand = false;
            break;

        case Action::DELETE_NEXT_CHAR:
            editor->addCommand(make_unique<Command>(std::move(command)));
            deleteNextChar(multiplier);
            endCommand = false;
            break;
        case Action::DELETE_PREVIOUS_CHAR:
            editor->addCommand(make_unique<Command>(std::move(command)));
            deletePreviousChar(multiplier);
            endCommand = false;
            break;

        case Action::YANK_LINE: {
            clipboard.setLinewise(true);
            clipboard.clear(false);
            int row = cursor.getRow();
            int endRow = row + multiplier - 1;
            if (endRow >= totalRows) endRow = totalRows - 1;
            for (; row<=endRow; ++row) {
                clipboard.addLine(editor->getTextBuffer()->getLine(row));
            }
            break;
        }
        case Action::YANK_MOTION: {
            auto [start, end] = executeMotion(value, multiplier);
            
            // only j, k are linewise motions
            if (clipboard.isLinewise()) {
                if (start.row == end.row) break;
                for (int row = start.row; row <= end.row; ++row) {
                    clipboard.addLine(editor->getTextBuffer()->getLine(row));
                }
            } else {
                string& line = editor->getTextBuffer()->getLine(start.row);
                int yankLength = end.col - start.col;
                if (yankLength > 0 && static_cast<size_t>(start.col + yankLength) <= line.size()) {
                    string yanked = line.substr(start.col, yankLength);
                    clipboard.addText(yanked);
                }
            }
            cursor.setRow(start.row);
            cursor.setCol(start.col);
            break;
        }

        case Action::PASTE_AFTER:
            editor->addCommand(make_unique<Command>(std::move(command)));
            pasteAfter(multiplier);
            endCommand = false;
            break;
            
        case Action::PASTE_BEFORE:
            editor->addCommand(make_unique<Command>(std::move(command)));
            pasteBefore(multiplier);
            endCommand = false;
            break;

        case Action::CHANGE_LINE: {
            editor->addCommand(make_unique<Command>(std::move(command)));
            changeLine(multiplier);
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        }

        case Action::CHANGE_MOTION: {
            editor->addCommand(make_unique<Command>(std::move(command)));
            deleteMotion(value, multiplier);
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        }

        case Action::DELETE_LINE: {
            editor->addCommand(make_unique<Command>(std::move(command)));
            deleteLine(multiplier);
            endCommand = false;
            break;
        }

        case Action::DELETE_MOTION: {
            editor->addCommand(make_unique<Command>(std::move(command)));
            deleteMotion(value, multiplier);
            endCommand = false;
            break;
        }

        case Action::REPLACE_CHAR:
            // check if multiplier > col to end of line
            if (multiplier > editor->getLineWidth(cursor.getRow()) - cursor.getCol()) break;
            editor->addCommand(make_unique<Command>(std::move(command)));
            deleteNextChar(multiplier);
            editor->insertText(cursor.getPosition(), string(multiplier, value));
            cursor.decrementCol(1);
            endCommand = false;
            break;

        case Action::SUBSTITUTE_CHAR: {
            editor->addCommand(make_unique<Command>(std::move(command)));
            int charsToEnd = editor->getLineWidth(cursor.getRow()) - cursor.getCol();
            if (multiplier > charsToEnd)
                multiplier = charsToEnd;
            deleteNextChar(multiplier);
            editor->setMode(ModeType::INSERT);
            endCommand = false;
            break;
        }

        case Action::JOIN_LINES: {
            // 1 J and 2 J both = J
            int m = multiplier - 1;
            if (m < 1) m = 1;
            for (int i=0; i<m; ++i) {
                editor->addCommand(make_unique<Command>(std::move(command)));
    
                if (cursor.getRow() == editor->getRows() - 1) break;
    
                cursor.incrementLine(1);
                cursor.resetCol();
    
                editor->insertText(cursor.getPosition(), " ");
                cursor.resetCol();
    
                int prevLineWidth = editor->getLineWidth(cursor.getRow() - 1);
                editor->joinLines(cursor.getRow());
                cursor.decrementLine(1);
                cursor.setCol(prevLineWidth);
            }
            endCommand = false;
            break;
        }

        case Action::UNDO:
            for (int k=0; k<multiplier; ++k) {
                editor->undo();
            }
            break;

        case Action::REPEAT_LAST_CHANGE:
            editor->repeatLastChange(multiplier);
            break;

        case Action::RECORD_MACRO:
            editor->recordMacro(value);
            break;
        case Action::PLAY_MACRO:
            editor->playMacro(value);
            break;
        case Action::END_MACRO:
            editor->endMacro();
            break;

        case Action::INSERT_NEWLINE:
            insertNewline(true);
            endCommand = false;
            break;
        case Action::INSERT_CHAR: {
            string s(1, command.getValue());
            editor->insertText(cursor.getPosition(), s);
            endCommand = false;
            break;
        }
        case Action::INSERT_ESCAPE: {
            editor->setMode(ModeType::NORMAL);
            cursor.decrementCol(1);
            endCommand = false;
            break;
        }
        case Action::INSERT_BACKSPACE:
            insertBackspace();
            endCommand = false;
            break;

        case Action::WRITE_FILE:
            editor->writeFile(command.getFilename());
            break;
        case Action::WRITE_FILE_AND_EXIT:
            editor->writeFile(command.getFilename());
            editor->exit();
            break;
        case Action::EXIT_WITHOUT_SAVING:
            editor->exitWithoutSaving();
            break;
        case Action::EXIT:
            editor->exit();
            break;
        case Action::READ_FILE: {
            string filename = command.getFilename();
            editor->addCommand(make_unique<Command>(std::move(command)));
            editor->readFile(filename);
            break;
        }
        case Action::MOVE_TO_START_OF_FILE:
            cursor.setRow(0);
            cursor.resetCol();
            break;
        case Action::MOVE_TO_END_OF_FILE:
            cursor.setRow(editor->getRows() - 1);
            cursor.resetCol();
            break;
        case Action::MOVE_TO_LINE:
            int line = stoi(command.getFilename());
            if (line > editor->getRows()) line = editor->getRows();
            cursor.setRow(line - 1);
            cursor.resetCol();
            break;
    }

    if (!invalid) {
        editor->updateViews(editor->getTextBuffer()->getLines(), editor->getCursor().getRow(), editor->getCursor().getCol());
        editor->getKeysBuffer().clear();
        editor->updateViews(editor->getKeysBuffer());
    }

    if (endCommand) {
        editor->clearLastCommandKeys();
    }
}

// pair<Position, Position>
// handles clearing clipboard and setting linewise flag
std::pair<Position, Position> VimHandler::executeMotion(char value, int multiplier) {
    Editor* editor = this->editor;
    Motion* motion = editor->getMotion();
    Cursor& cursor = editor->getCursor();
    Position start = cursor.getPosition();
    Clipboard& clipboard = editor->getClipboard();
    clipboard.setLinewise(false);
    clipboard.clear(false);
    switch (value) {
        case 'h':
            motion->moveLeft(multiplier);
            break;
        case 'j':
            motion->moveDown(multiplier);
            clipboard.setLinewise(true);
            break;
        case 'k':
            motion->moveUp(multiplier);
            clipboard.setLinewise(true);
            break;
        case 'l':
            motion->moveRight(multiplier);
            break;
        case '0':
            motion->moveToStartOfLine();
            break;
        case '^':
            motion->moveToStartOfLineNonWS();
            break;
        case '$':
            motion->moveToEndOfLine(true);
            break;
        case 'w':
            motion->moveToNextWord(multiplier);
            break;
        case 'b':
            motion->moveToPreviousWord(multiplier);
            break;
        case 'f':
            motion->moveToNextChar(value, multiplier);
            break;
        case 'F':
            motion->moveToPreviousChar(value, multiplier);
            break;
        case '%':
            motion->moveToMatchingBracket(multiplier);
            break;
    }
    Position end = cursor.getPosition();
    if (start.row > end.row) swap(start, end);
    else if (start.row == end.row && start.col > end.col) swap(start, end);
    return make_pair(start, end);
}

void VimHandler::insertNewline(bool incrementLine) {
    Cursor& cursor = editor->getCursor();
    int currentRow = cursor.getRow();
    int currentCol = cursor.getCol();
    editor->splitLine(currentRow, currentCol);
    
    if (incrementLine) {
        cursor.incrementLine(1);
    }
    cursor.resetCol();
}

void VimHandler::deleteNextChar(int multiplier) {
    Cursor& cursor = editor->getCursor();
    Clipboard& clipboard = editor->getClipboard();
    clipboard.setLinewise(false);
    clipboard.clear();
    
    for (int k=0; k<multiplier; ++k) {
        int currentRow = cursor.getRow();
        int currentCol = cursor.getCol();
        int lineWidth = editor->getLineWidth(currentRow);
        if (currentCol >= lineWidth) {
            break;
        }
        string deleted = editor->deleteText(
            Position{currentRow, currentCol},
            Position{currentRow, currentCol + 1}
        );
        clipboard.addText(deleted);
    }
}

void VimHandler::deletePreviousChar(int multiplier) {
    Cursor& cursor = editor->getCursor();
    Clipboard& clipboard = editor->getClipboard();
    clipboard.setLinewise(false);
    clipboard.clear();
    
    for (int k=0; k<multiplier; ++k) {
        int currentRow = cursor.getRow();
        int currentCol = cursor.getCol();
        if (currentCol == 0) break;
        string deleted = editor->deleteText(
            Position{currentRow, currentCol - 1},
            Position{currentRow, currentCol}
        );
        clipboard.addText(deleted);
        cursor.decrementCol(1);
    }
}

void VimHandler::pasteAfter(int multiplier) {
    Cursor& cursor = editor->getCursor();
    Motion* motion = editor->getMotion();
    Clipboard& clipboard = editor->getClipboard();
    vector<string> clipboardLines = clipboard.getLines();
    
    for (int k=0; k<multiplier; ++k) {
        if (clipboard.isLinewise()) {
            motion->moveToEndOfLine(false);
            insertNewline(true);

            int startRow = cursor.getRow();

            for (size_t i=0; i<clipboardLines.size(); ++i) {
                editor->insertText(cursor.getPosition(), clipboardLines[i]);
                if (i != clipboardLines.size() - 1) {
                    insertNewline(true);
                }
            }

            cursor.setRow(startRow);
            cursor.resetCol();
        } else {
            cursor.incrementCol(1, false);
            if (clipboardLines.size() > 1) {
                editor->splitLine(cursor.getRow(), cursor.getCol());
                for (size_t i=0; i<clipboardLines.size(); ++i) {
                    if (i == 0) editor->insertText(cursor.getPosition(), clipboardLines[0]);
                    else if (i == clipboardLines.size() - 1)
                        editor->insertText(cursor.getPosition(), clipboardLines[i]);
                    else {
                        insertNewline(true);
                        editor->insertText(cursor.getPosition(), clipboardLines[i]);
                    }
                }
            } else {
                editor->insertText(cursor.getPosition(), clipboardLines[0]);
            }
            cursor.decrementCol(1);
        }
    }
}

void VimHandler::pasteBefore(int multiplier) {
    Cursor& cursor = editor->getCursor();
    Motion* motion = editor->getMotion();
    Clipboard& clipboard = editor->getClipboard();
    vector<string> clipboardLines = clipboard.getLines();
    
    for (int k=0; k<multiplier; ++k) {
        if (clipboard.isLinewise()) {
            motion->moveToStartOfLine();
            insertNewline(false);

            int startRow = cursor.getRow();

            for (size_t i=0; i<clipboardLines.size(); ++i) {
                editor->insertText(cursor.getPosition(), clipboardLines[i]);
                if (i != clipboardLines.size() - 1) {
                    insertNewline(true);
                }
            }

            cursor.setRow(startRow);
            cursor.resetCol();
        } else {
            if (clipboardLines.size() > 1) {
                editor->splitLine(cursor.getRow(), cursor.getCol());
                for (size_t i=0; i<clipboardLines.size(); ++i) {
                    if (i == 0) editor->insertText(cursor.getPosition(), clipboardLines[0]);
                    else if (i == clipboardLines.size() - 1)
                        editor->insertText(cursor.getPosition(), clipboardLines[i]);
                    else {
                        insertNewline(true);
                        editor->insertText(cursor.getPosition(), clipboardLines[i]);
                    }
                }
            } else {
                editor->insertText(cursor.getPosition(), clipboardLines[0]);
            }
            cursor.decrementCol(1);
        }
    }
}

void VimHandler::deleteLine(int multiplier) {
    Editor* editor = this->editor;
    Cursor& cursor = editor->getCursor();
    Clipboard& clipboard = editor->getClipboard();
    int totalRows = editor->getRows();
    
    clipboard.setLinewise(true);
    clipboard.clear(false);
    int startRow = cursor.getRow();
    int endRow = startRow + multiplier - 1;
    if (endRow >= totalRows) endRow = totalRows - 1;
    
    for (int row = startRow; row <= endRow; ++row) {
        clipboard.addLine(editor->getTextBuffer()->getLine(row));
    }
    for (int row = startRow; row <= endRow; ++row) {
        int lineWidth = editor->getLineWidth(row);
        editor->deleteText(Position{row, 0}, Position{row, lineWidth});
    }
    int rowsToRemove = endRow - startRow + 1;
    int currentRow = endRow;
    for (int i = 0; i < rowsToRemove && currentRow > 0; ++i) {
        editor->joinLines(currentRow);
        --currentRow;
    }
    if (startRow == 0) {
        cursor.setRow(0);
    } else if (endRow == totalRows - 1) {
        cursor.setRow(startRow - 1);
    } else {
        cursor.setRow(startRow);
    }
    cursor.resetCol();
}

void VimHandler::changeLine(int multiplier) {
    Cursor& cursor = editor->getCursor();
    Clipboard& clipboard = editor->getClipboard();
    Motion* motion = editor->getMotion();
    int totalRows = editor->getRows();
    
    clipboard.setLinewise(true);
    clipboard.clear(false);
    int startRow = cursor.getRow();
    int endRow = startRow + multiplier - 1;
    if (endRow >= totalRows) endRow = totalRows - 1;
    
    for (int row = startRow; row <= endRow; ++row) {
        clipboard.addLine(editor->getTextBuffer()->getLine(row));
    }
    
    int lastLineRow = startRow;
    if (multiplier > 1) {
        int linesToDelete = multiplier - 1;
        int deleteEndRow = startRow + linesToDelete - 1;
        if (deleteEndRow >= totalRows) deleteEndRow = totalRows - 1;
        
        for (int row = startRow; row <= deleteEndRow; ++row) {
            int lineWidth = editor->getLineWidth(row);
            editor->deleteText(Position{row, 0}, Position{row, lineWidth});
        }
        
        if (startRow == 0) {
            editor->getTextBuffer()->removeLine(0);
            int remainingLines = linesToDelete - 1;
            for (int i = 0; i < remainingLines; ++i) {
                if (editor->getRows() > 0 && i < editor->getRows()) {
                    int lineWidth = editor->getLineWidth(0);
                    editor->deleteText(Position{0, 0}, Position{0, lineWidth});
                    editor->getTextBuffer()->removeLine(0);
                }
            }
            lastLineRow = 0;
        } else {
            int rowsToRemove = deleteEndRow - startRow + 1;
            int currentRow = deleteEndRow;
            for (int i = 0; i < rowsToRemove && currentRow > 0; ++i) {
                editor->joinLines(currentRow);
                --currentRow;
            }
            lastLineRow = startRow;
        }
    }
    
    int lineWidth = editor->getLineWidth(lastLineRow);
    if (lineWidth > 0) {
        editor->deleteText(Position{lastLineRow, 0}, Position{lastLineRow, lineWidth});
    }
    
    cursor.setRow(lastLineRow);
    motion->moveToStartOfLineNonWS();
}

void VimHandler::deleteMotion(char value, int multiplier) {
    Editor* editor = this->editor;
    Cursor& cursor = editor->getCursor();
    Clipboard& clipboard = editor->getClipboard();

    auto [start, end] = executeMotion(value, multiplier);
            
    // only j, k are linewise motions
    if (clipboard.isLinewise()) {
        if (start.row == end.row) return;
        for (int row = start.row; row <= end.row; ++row) {
            clipboard.addLine(editor->getTextBuffer()->getLine(row));
        }
        for (int row = start.row; row <= end.row; ++row) {
            int lineWidth = editor->getLineWidth(row);
            editor->deleteText(Position{row, 0}, Position{row, lineWidth});
        }
        int rowsToRemove = end.row - start.row + 1;
        int currentRow = end.row;
        for (int i = 0; i < rowsToRemove && currentRow > 0; ++i) {
            editor->joinLines(currentRow);
            --currentRow;
        }
        if (start.row == 0 && editor->getRows() == 0) {
            editor->getTextBuffer()->addLine("");
            cursor.setRow(0);
        } else if (start.row > 0) {
            cursor.setRow(start.row - 1);
        } else {
            cursor.setRow(0);
        }
        cursor.resetCol();
    } else {
        string deleted = editor->deleteText(start, end);
        clipboard.addLine(deleted);
        cursor.setRow(start.row);
        cursor.setCol(start.col);
    }
}

void VimHandler::insertBackspace() {
    Cursor& cursor = editor->getCursor();
    
    if (cursor.getCol() == 0) {
        int currentRow = cursor.getRow();
        if (currentRow > 0) {
            int prevLineWidth = editor->getLineWidth(currentRow - 1);
            editor->joinLines(currentRow);
            cursor.decrementLine(1);
            cursor.setCol(prevLineWidth);
        }
    } else {
        Position end = cursor.getPosition();
        cursor.decrementCol(1);
        Position start = cursor.getPosition();
        editor->deleteText(start, end);
    }
}
