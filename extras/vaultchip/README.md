# VaultChip

VaultChip is the custom symmetric cipher used to encrypt **Super Gambling II**
save files (`save.vc`). This folder contains the standalone encryption library
and a small command-line tool for encrypting, decrypting, and inspecting save
data.

- `cipher.h` / `cipher.cpp` — reusable library implementation.
- `cli.cpp` — command-line interface.

The game encrypts saves with the key `SuperGamblingII`.

## Build

```sh
cd extras/vaultchip
make
```

This produces `./vaultchip`.

## Usage

Encrypt or decrypt text directly:

```sh
./vaultchip encrypt SuperGamblingII "hello world"
./vaultchip decrypt SuperGamblingII "<encrypted string>"
```

Or run it interactively:

```sh
./vaultchip interactive
```

Interactive commands:

- `encrypt` — prompt for a key and plaintext, print the encrypted result
- `decrypt` — prompt for a key and ciphertext, print the decrypted result
- `quit` / `exit` — leave the tool

## Library

Include `cipher.h` and compile `cipher.cpp` alongside your program, then use:

```cpp
#include "cipher.h"

std::string encrypted = VaultChip::encrypt(plaintext, "SuperGamblingII");
std::string decrypted = VaultChip::decrypt(encrypted, "SuperGamblingII");
```

`encodePrintable()` and `decodePrintable()` expose the Base64 layer used by
the cipher.

## Notes

- VaultChip is a custom cipher intended to discourage casual save tampering,
  not as a replacement for a standard cryptographic library.
- The save editor in `../save-editor/` links against this implementation.
