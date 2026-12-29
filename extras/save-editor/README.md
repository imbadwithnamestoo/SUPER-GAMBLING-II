# Save Editor

An interactive CLI save file editor for **Super Gambling II**, styled after the
game's own terminal UI (box drawing, colors, arrow-key navigation).

It reads both encrypted (`VaultChip`) and plaintext (`WITH_SAVE_CRYPTO=0`) saves,
validates all 94 fields the same way the game does, and writes changes back
atomically. Before overwriting a save, it copies the previous file to
`<save>.bak`.

## Build

```sh
cd extras/save-editor
make
```

This uses the shared VaultChip implementation in `../vaultchip/`.

## Run

```sh
./save-editor                 # edit the game's default save file
./save-editor --file path.vc  # edit a specific save file
./save-editor path.vc         # shorthand
```

Default save location:

- Linux/macOS: `$XDG_DATA_HOME/supergambling/save.vc` or
  `~/.local/share/supergambling/save.vc`
- Windows: `%LOCALAPPDATA%\supergambling\save.vc` (with fallbacks matching the
  game)

## Controls

| Key | Action |
|-----|--------|
| Arrow keys | Navigate / scroll |
| Enter | Select, edit a value, or toggle a boolean/achievement |
| Esc | Go back / cancel an edit |
| Backspace | Delete a character while editing |
