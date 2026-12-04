# Computer Graphics Lab -- Linux build
#   make            build all 18 programs into build/
#   make run01      build and run experiment 01
#   make run18      build and run experiment 18
#   make clean      remove build/
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Iinclude
LDLIBS   ?= -lX11

SRC := $(wildcard exp*.cpp)
BIN := $(patsubst %.cpp,build/%,$(SRC))

.PHONY: all clean list

all: $(BIN)

build/%: %.cpp include/graphics.h include/conio.h
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)

run%:
	@f=$$(ls exp$*_*.cpp 2>/dev/null | head -n 1); \
	if [ -z "$$f" ]; then echo "No experiment $*"; exit 1; fi; \
	b="build/$${f%.cpp}"; \
	mkdir -p build; \
	$(CXX) $(CXXFLAGS) "$$f" -o "$$b" $(LDLIBS) && "./$$b"

list:
	@ls exp*.cpp

clean:
	rm -rf build
