# Super Gambling II

You owe the house 100 grand. The only way out is the table.

A terminal-based blackjack game about debt, a dealer who remembers you, 
fifty achievements, a Black Market, and a prestige loop that never really ends.

**[Visit the official website at supergambling.site](https://supergambling.site)** for the full player wiki, technical docs, achievements list, and lore.

## Play

Download the pre-compiled binary for your platform from the [Releases](https://github.com/imbadwithnamestoo/SUPER-GAMBLING-II/releases) page.

Or, if you're on Linux/macOS and have `make` installed, build from source:

    make
    ./supergambling

## Build from Source

Requires a C++17 compiler and `make`.

    make

Produces `./supergambling`.

### Build Options

You can tweak the build with flags:

    make SAVE_FILE=alice.vc        # use a different save filename
    make WITH_SAVE_CRYPTO=0        # plaintext save (for debugging)

Changing any flag requires a clean build first:

    make clean && make WITH_SAVE_CRYPTO=0

## Install

System-wide (requires sudo):

    sudo make install

Installs to `/usr/local/bin/supergambling`.

User-local (no sudo):

    make install PREFIX=$HOME/.local

Installs to `~/.local/bin/supergambling`.

Uninstall with the same prefix you used to install:

    sudo make uninstall
    # or:
    make uninstall PREFIX=$HOME/.local

## How to Play

You start with 250 chips and 100,000 debt. Bet chips, play blackjack against 
the dealer, and use your winnings to pay down the debt.

- **Hit** - take another card
- **Stand** - keep your hand
- **Items** - use a purchased item (Card Counter, Stacked Deck, etc.)
- **Black Market** - buy items with chips
- **Profile -> Pay Debt** - put chips toward the debt
- **Prestige** - unlocks once the debt is cleared; resets chips, raises the 
  debt, and keeps your achievements, items, and records

Clear the debt to see the ending. The dealer has more to say at higher 
prestige levels.

## Controls

| Key | Action |
|-----|--------|
| Arrow keys | Navigate menus |
| Enter | Select / confirm |

## Save File

Progress is stored at:

    ~/.local/share/supergambling/save.vc

If `XDG_DATA_HOME` is set, the save goes to 
`$XDG_DATA_HOME/supergambling/save.vc` instead.

Delete that file to reset progress. The save is encrypted to discourage 
tampering; build with `WITH_SAVE_CRYPTO=0` for a plaintext save.

## Extras

Additional tools live in the `extras/` folder:

- `extras/vaultchip/` - standalone VaultChip encryption library and CLI tool.
- `extras/save-editor/` - interactive save file editor with a game-styled UI.

Build both with:

    make extras

## Website Source

The source for the companion website is in the `web/` folder. You can open 
`web/index.html` in any browser to view it offline.
