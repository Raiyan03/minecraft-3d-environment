CXXFLAGS ?= -O2
CPPFLAGS += -isystem third_party/angel -Isrc
LDLIBS += -lglut -lGLEW -lGL
objects := build/main.o build/simulation.o build/render.o build/InitShader.o

.PHONY: all run test clean
all: build/blockyard

build/blockyard: $(objects)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

vpath %.cc src third_party/angel tests
build/%.o: %.cc | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Wall -Wextra -MMD -MP -c $< -o $@

build:
	mkdir -p $@

run: build/blockyard
	./build/blockyard

test: build/check.o build/simulation.o
	$(CXX) $(LDFLAGS) $^ -o build/check
	./build/check

clean:
	rm -rf build

-include build/*.d
