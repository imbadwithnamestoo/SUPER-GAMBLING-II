PREFIX   ?= /usr/local
BINDIR   ?= $(PREFIX)/bin
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
TARGET   := supergambling

SAVE_FILE        ?= save.vc
WITH_SAVE_CRYPTO ?= 1

DEFINES := -DSAVE_FILE_NAME='"$(SAVE_FILE)"' \
           -DWITH_SAVE_CRYPTO=$(WITH_SAVE_CRYPTO)

SRC := $(wildcard *.cpp) $(wildcard src/*.cpp)
OBJ := $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(DEFINES) -c $< -o $@

install: $(TARGET)
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(TARGET) $(DESTDIR)$(BINDIR)/

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all install uninstall clean