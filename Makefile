CXX      := g++-14
CXXFLAGS := -std=c++20 -fmodules-ts -Wall -g
LDFLAGS  := -lncurses

OBJS := editor/position.o controller/key.o command/action.o command/edit.o editor/motion.o \
        controller/controller.o editor/text-buffer.o editor/text-buffer-impl.o \
        command/command.o command/command-impl.o \
        command/insertion.o command/insertion-impl.o \
        command/deletion.o command/deletion-impl.o \
        command/newline-insertion.o command/newline-insertion-impl.o \
        command/newline-deletion.o command/newline-deletion-impl.o \
        mode/mode.o mode/mode-impl.o mode/normal-mode.o mode/normal-mode-impl.o mode/insert-mode.o mode/insert-mode-impl.o \
        view/view.o editor/handler.o \
        editor/model.o editor/model-impl.o \
        editor/clipboard.o editor/clipboard-impl.o \
        editor/editor.o editor/editor-impl.o editor/cursor-impl.o \
        editor/vim-motion.o editor/vim-motion-impl.o \
        editor/vim-handler.o editor/vim-handler-impl.o \
        view/cursesview.o view/cursesview-impl.o \
        controller/curseskeyboard.o controller/curseskeyboard-impl.o \
        main.o

all: vm

vm: stdmodules $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS)

stdmodules:
	$(CXX) -std=c++20 -fmodules-ts -c -x c++-system-header \
	    iostream fstream memory sstream string vector set utility stdexcept clocale map cctype

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o vm
	rm -f editor/*.o controller/*.o command/*.o mode/*.o view/*.o
	rm -rf gcm.cache

.PHONY: all clean stdmodules
