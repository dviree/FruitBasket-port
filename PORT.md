# Modified FruitBasket: port to the newer game update

This is a changed version of FruitBasket 0.3.10 by hadobedo (https://github.com/hadobedo/FruitBasket), GPL-3.0, changed 2026-12-29.
It is not an official build. Report problems with it to whoever gave it to you, not to hadobedo.

Changed: the game addresses, signatures and checksums (sdk/runtime, sdk/game) and the tests that name them; the feed
manager is found through the object it is now part of.
`install-fgng.elf` carries johnnybarroso's community build of Swordpdf's FGNG (01.003.001) in place of FGNG 1.0.0, which
is for 01.002.001.
Off in this port: area names (the call can't be written in one store), moving pictures (four system calls not found yet),
and four entries of the address table for apps (SET_ENTITY_AS_MISSION_ENTITY, DOES_ENTITY_BELONG_TO_THIS_SCRIPT,
NATIVE_FEED_TOAST, NATIVE_FEED_HELP).
If the game's code at any of phoned's places is not the expected one, nothing is written to the game.
Not tested on a console yet.
