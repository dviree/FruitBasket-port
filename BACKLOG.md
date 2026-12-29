# Backlog

## >RESUME HERE

Try the build on a console (PPSA38500): first `FruitBasket-port.elf` alone, then with `install-fgng.elf`.
If it fails, start with `/data/fruitbasket/phoned/phoned.log`, and `/data/ps5-fg-ng/report.zip` for FGNG.

## Known problems

- FruitBasket's store is still hadobedo's: updating FruitBasket there installs the original, for the older game
  (`DEFAULT_SOURCE` in `apps/fruitbasket/app.c`).
- The FGNG build is made for 01.003.001. Whether it accepts 01.003.002 is not known.
- FGNG's package version is 1.0.0.1 here. A later version in the store (1.0.1) would replace it with the original.
- `apps/imetest`, `nativetest` and `toasttest` still say `game='01.002.001'`. They are not released.
- `docs/` and several comments still describe 01.002.001 addresses.

## Off in this port

- Area names: the call can't be written in one store.
- Moving pictures: four system calls not found yet.
- Address table: SET_ENTITY_AS_MISSION_ENTITY, DOES_ENTITY_BELONG_TO_THIS_SCRIPT, NATIVE_FEED_TOAST, NATIVE_FEED_HELP.

## Ideas

- PPSA01547: the title ID is fixed to PPSA38500 in `sdk/runtime/host.c` (`TITLE`) and `sdk/runtime/fbgame.h`
  (`FB_GAME_TITLE`). FGNG's source says both have the same code at 01.003.001.
