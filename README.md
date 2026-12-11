# Super Gambling II

A terminal-based blackjack game where you owe the house 100 grand.

## Building

Requires a C++11 compiler.

```
g++ -std=c++11 -o SuperGamblingII main.cpp src/*.cpp
```

Run the game:

```
./SuperGamblingII
```

You can also download the pre-compiled binaries within releases.

## Controls

| Key | Action |
|-----|--------|
| Arrow Keys | Navigate menus |
| Enter | Select / confirm |

## Save File

Your progress is stored in `save.vc` in the working directory. Delete it to reset your progress. The save file is encrypted to discourage tampering.

## Installing (Linux)

A Makefile for proper installation is planned. For now, compile the binary (or download from releases) and run it from its directory. If you want to launch it from anywhere, move it to a directory on your `PATH` (e.g. `/usr/local/bin`).
