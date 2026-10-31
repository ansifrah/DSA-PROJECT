CXX ?= g++
CXXFLAGS ?= -std=c++17
CPPFLAGS ?= -I. -IHash
TARGET := product.exe
SOURCES := $(wildcard *.cpp) $(wildcard Hash/*.cpp) $(wildcard VectPro/*.cpp) $(wildcard Trie/*.cpp)
HEADERS := $(wildcard *.hpp) $(wildcard Hash/*.hpp) $(wildcard VectPro/*.hpp) $(wildcard Trie/*.hpp)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

clean:
	cmd /C if exist $(TARGET) del /Q $(TARGET)