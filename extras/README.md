# Extras

Standalone tools and libraries that support **Super Gambling II**.

## Contents

- [`vaultchip/`](vaultchip/README.md) — The standalone VaultChip cipher library and
  CLI tool used to encrypt/decrypt save files. Build with `make` to produce
  `vaultchip`.
- [`save-editor/`](save-editor/README.md) — An interactive, game-styled CLI save
  file editor. It supports encrypted and plaintext saves, validates all fields,
  and creates a `.bak` backup before writing. Build with `make` to produce
  `save-editor`.

## Build everything

From the repository root:

```sh
make extras
```

Or build each tool individually:

```sh
make -C extras/vaultchip
make -C extras/save-editor
```

To remove the built extras binaries:

```sh
make clean-extras
```
