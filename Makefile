SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,debug/obj/%.o,$(SRC))
CFLAGS := -Wall -Wextra -O2 $(shell pkg-config --cflags sdl3 sdl3-ttf)
LIBS := $(shell pkg-config --libs sdl3 sdl3-ttf)
TARGET := ascii_demo

all: $(TARGET)

$(TARGET): $(OBJ)
	g++ $(OBJ) -o debug/bin/$@ $(LIBS)

debug/obj/%.o: src/%.cpp
	mkdir -p debug
	g++ -c $< -o $@ $(CFLAGS)

clean:
	rm -rf debug/bin debug/obj