CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
TARGET := vaultchip
SRC := cli.cpp cipher.cpp

all: $(TARGET)

$(TARGET): $(SRC) cipher.h
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean
