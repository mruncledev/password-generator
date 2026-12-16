# Password Generator (V1.0.0)

[English](README.md) | [فارسی](README.fa.md)

A lightweight, stateless, deterministic password generator written in C++. It derives passwords locally in memory using **PBKDF2-HMAC-SHA256** via OpenSSL, so nothing is saved to disk or sent over the network.

## Quick Start (Windows)

Download the prebuilt `password_generator.exe` from the [Releases](https://github.com/mruncledev/password-generator/releases/latest) page and run it directly. OpenSSL and the C/C++ runtime are statically linked, so no extra DLLs, MSYS2, or `pacman` setup are required.

## How It Works

1. Reads three inputs from standard input: a secret code, a site address, and a username or email.
2. Trims leading and trailing whitespace (`" \t\r\n"`) from each input and extracts the host portion from the site address (stripping any `scheme://` prefix and anything starting at `/`, `#`, or `?`).
3. Builds a length-prefixed salt from `"v1"`, the normalized address, and the username using `<byte_length>|<value>` fields to prevent delimiter ambiguity.
4. Derives 64 bytes using `PKCS5_PBKDF2_HMAC` with `EVP_sha256()` and `600,000` iterations.
5. Maps the derived bytes deterministically into a 20-character password containing lowercase letters (`a-z`), uppercase letters (`A-Z`), digits (`0-9`), and symbols (`@#_`), then shuffles the characters deterministically.

## Build from Source

### Requirements

- C++20 compatible compiler (e.g., MinGW-w64 / GCC in MSYS2 UCRT64 on Windows)
- CMake 3.20 or newer
- OpenSSL development libraries (for static MinGW builds: `C:/msys64/ucrt64/lib/libcrypto.a` and headers in `C:/msys64/ucrt64/include`)

### Build Steps (Windows / MSYS2 UCRT64)

```bash
pacman -S mingw-w64-ucrt-x86_64-openssl
cmake -S . -B build
cmake --build build
```

On MinGW, `CMakeLists.txt` statically links `libcrypto.a`, `libgcc`, `libstdc++`, and Windows system libraries (`ws2_32`, `crypt32`, `bcrypt`, `z`) to produce a standalone executable. If MSYS2 is installed outside `C:/msys64`, update the paths in `CMakeLists.txt` before building.

## Usage

Run `password_generator.exe` and enter the requested fields:

```text
PASSWORD GENERATOR V1.0.0
For usage instructions and help, see README.md

Secret code . . . : <your-secret-code>
Site address . .  : https://example.com
Username of email : user@example.com

PASSWORD: <generated-20-char-password>
Press ENTER to exit
```

Entering the exact same inputs always produces the same password. In terminals that support OSC 8 hyperlinks (such as Windows Terminal), `README.md` in the banner is clickable (`Ctrl` + click).

## Important Notes

- Changing the iteration count (`600000`), salt format (`v1`), address normalization, or character sets (`a-z`, `A-Z`, `0-9`, `@#_`) changes all generated passwords.
- Input is currently read from standard input in plain text; avoid running it in shared terminals or recorded sessions.
- The current implementation targets Windows (`<windows.h>` and `<conio.h>`).
