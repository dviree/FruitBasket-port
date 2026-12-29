# Snapshot (2026-12-29)

- `sdk/runtime/host.c`: **phoned**, the resident payload (`release/FruitBasket.elf`). Finds the game, checks version and
  code CRCs (`SITES`), writes the code caves and hooks, runs the installed apps and payloads. Carries the FruitBasket app.
- `sdk/runtime/*.asm`, `ctl.inc`, `mkcaves.py`: the code put into the game, and the control block shared with it.
- `sdk/runtime/client.c`, `phone.h`: the library each app links. Apps talk to phoned over local UDP (`proto.h`).
- `sdk/runtime/install.c`: the `install-<app>.elf` installer. Can carry one extra payload (`INCLUDE_ELF`).
- `sdk/game/<version>.txt`: game addresses for apps, each with its expected bytes (`sdk/tools/gametable.py`).
- `sdk/layout/phonekit`: the Python layout compiler (`layout.py` in each app). `sdk/tools`: build, check and preview tools.
- `sdk/audiod`: the audio mixer. `sdk/react-native`: optional React Native apps.
- `apps/fruitbasket`: the store app. `apps/fgng`: phone settings for FGNG, read from FGNG's own web page; its Makefile
  picks the FGNG payload (`FGNG_*`).
- `tests/`: PC tests, run by `tests/run.py`.
- `.github/workflows/build.yml`: builds and tests each push to main. Run by hand with a `version`, it also makes a release.

On the console: `/data/fruitbasket/apps/<slug>/` (apps), `/data/fruitbasket/phoned/` (state and log),
`/data/ps5-fg-ng/` (FGNG). In the game, FruitBasket's code is at 0x805ac0c0-0x805b0000 and FGNG's in the padding after the
game's own code (0x92c9300-0x92cc000).

More: `PORT.md` (what the port changes), `docs/internals.md` (how the hooks work), `docs/apps.md` (writing apps).
