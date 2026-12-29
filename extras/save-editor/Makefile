CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
TARGET := save-editor
SRC := save_editor.cpp ../vaultchip/cipher.cpp

all: $(TARGET)

$(TARGET): $(SRC) ../vaultchip/cipher.h
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean
