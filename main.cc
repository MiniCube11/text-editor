import <memory>;
import <string>;
import editor;
import cursesview;
import curseskeyboard;
import vimmotion;
import vimhandler;

using std::string;

int main(int argc, char* argv[]) {
    Editor editor;
    editor.addView(std::make_unique<CursesView>(&editor));
    editor.addController(std::make_unique<CursesKeyboard>());
    editor.setMotion(std::make_unique<VimMotion>(&editor));
    editor.setHandler(std::make_unique<VimHandler>(&editor));
    string filename = argc > 1 ? argv[1] : "";
    editor.run(filename);
}
