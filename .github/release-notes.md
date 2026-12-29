FruitBasket 0.3.10 for the newer game update (PPSA38500). A changed build, not an official one.

**Not tested on a console yet.** Close the game before you try it.

1. Start `FruitBasket-port.elf` before the game.
2. Wait for "FruitBasket is ready", start the game and open the phone.

- Using VIREE VI too? Turn off **Menu in the phone** on its Car page first.
- Do not update FruitBasket itself from its store: that installs the original, which is for the older game.
- FGNG: send `install-fgng.elf` with the game closed. It installs the phone app and [johnnybarroso's community build](https://github.com/johnnybarroso/ps5-fgng-gta6-ppsa01547) of Swordpdf's FGNG, made for game version 01.003.001.
- FGNG's LOSSLESS mode needs your own `lsfg4.ngp` in `/data/ps5-fg-ng/` ([how](https://github.com/johnnybarroso/ps5-fgng-gta6-ppsa01547/blob/main/docs/LSFG4.md)). MOTION and FSR3 don't.
- Off for now: area names and moving pictures in apps.
- If the game's code is not the expected one, nothing in the game is changed.

Something wrong? The log is `/data/fruitbasket/phoned/phoned.log`.

FruitBasket is made by [hadobedo](https://github.com/hadobedo/FruitBasket) (GPL-3.0). The source of this build is in this repository.
