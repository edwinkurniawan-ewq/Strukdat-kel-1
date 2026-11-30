CXX = g++

# Prefer pkg-config (Linux/macOS), fallback ke sdl2-config (MSYS2 Windows).
SDL_CFLAGS := $(shell pkg-config --cflags sdl2 2>/dev/null || sdl2-config --cflags 2>/dev/null || echo "-I/usr/include/SDL2")
SDL_LIBS := $(shell pkg-config --libs sdl2 2>/dev/null || sdl2-config --libs 2>/dev/null || echo "-lSDL2")

# libdl hanya ada di Linux; CMake memakai ${CMAKE_DL_LIBS} secara otomatis.
UNAME_S := $(shell uname -s 2>/dev/null)
ifeq ($(UNAME_S),Linux)
DL_LIBS = -ldl
else
DL_LIBS =
endif

CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude -Ilibs -Ilibs/imgui $(SDL_CFLAGS)
LDFLAGS = $(SDL_LIBS) $(DL_LIBS)

TARGET = bin/kamus_app
TEST_TARGET = bin/kamus_tests

CORE_SRCS = src/TextUtil.cpp \
            src/RedBlackTree.cpp \
            src/DictionaryData.cpp \
            src/Dictionary.cpp \
            src/BSODEasterEgg.cpp \
            src/MatrixEasterEgg.cpp \
            src/MemeEasterEgg.cpp \
            src/GlitchEasterEgg.cpp \
            src/TerminalEasterEgg.cpp \
            src/AppUI.cpp

IMGUI_CORE_SRCS = libs/imgui/imgui.cpp \
                  libs/imgui/imgui_draw.cpp \
                  libs/imgui/imgui_tables.cpp \
                  libs/imgui/imgui_widgets.cpp

IMGUI_BACKEND_SRCS = libs/imgui/imgui_impl_sdl2.cpp \
                     libs/imgui/imgui_impl_sdlrenderer2.cpp

SRCS = src/main.cpp $(CORE_SRCS) $(IMGUI_CORE_SRCS) $(IMGUI_BACKEND_SRCS)
OBJS = $(SRCS:.cpp=.o)

TEST_SRCS = tests/test_core.cpp $(CORE_SRCS) $(IMGUI_CORE_SRCS)
TEST_OBJS = $(TEST_SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@mkdir -p bin/data
	@cp -r data/. bin/data/
	@echo "=========================================================="
	@echo "Build Sukses! Jalankan aplikasi dengan: ./bin/kamus_app"
	@echo "atau ketik: make run"
	@echo "=========================================================="

$(TEST_TARGET): $(TEST_OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	@./$(TARGET)

test: $(TEST_TARGET)
	@./$(TEST_TARGET) data/dictionary.csv

clean:
	rm -rf bin $(OBJS) $(TEST_OBJS)

.PHONY: all run test clean
