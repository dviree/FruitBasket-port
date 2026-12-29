# FruitBasket port

A changed build of hadobedo's FruitBasket 0.3.10 for GTA VI 01.003.001 / 01.003.002 (PPSA38500, jailbroken PS5).

At the start of a task read `SNAPSHOT.md` (how the code fits together) and `BACKLOG.md` (what is left) before scanning
the repo. When a task is done, update `BACKLOG.md`, `SNAPSHOT.md` and this file where they changed.

## Build and test

- Needs clang, lld, llvm, nasm, python3 with numpy and Pillow, and `PS5_PAYLOAD_SDK` set to the unpacked payload SDK v0.50.
- On Ubuntu 24.04 some tests also need `libclang-rt-18-dev` (AddressSanitizer).
- `make release && make check` builds into `release/`. `make test` runs all tests, `make test T=<name>` one of them.
- `capacity_transition_test` refuses a `TMPDIR` under `/tmp`: set another, e.g. `TMPDIR=/var/tmp/fb`.
- The tests run on a PC. Nothing here proves that a change works on a console: say so.

## Rules

- Never guess a game address. Each needs its expected bytes or CRC, and a mismatch must write nothing to the game.
- Never commit game files, `.elf` files or anything in `build/`.
- Payloads by others are fetched at build time from a fixed release and checked against a SHA-256.
- Keep the credits and GPL-3.0 notices. Problems with this port are not reported to hadobedo.
