# Modified FruitBasket: port to the newer game update

This is a changed version of FruitBasket 0.3.10 by hadobedo (https://github.com/hadobedo/FruitBasket), GPL-3.0, changed 2026-12-29.
It is not an official build. Report problems with it to whoever gave it to you, not to hadobedo.

Changed: the game addresses, signatures and checksums (sdk/runtime, sdk/game) and the tests that name them; the feed
manager is found through the object it is now part of.
The FGNG app installs johnnybarroso's community build of FGNG (Swordpdf's 1.0.0 is for the older game only).
Off in this port: area names (the call can't be written in one store), moving pictures (four system calls not found yet),
and four entries of the address table for apps (SET_ENTITY_AS_MISSION_ENTITY, DOES_ENTITY_BELONG_TO_THIS_SCRIPT,
NATIVE_FEED_TOAST, NATIVE_FEED_HELP).
phoned's code and data moved with libSceNpCppWebApi.prx (0x801a0000 -> 0x801ac000): sdk/runtime/spring.inc, ctl.inc, host.c. The places are from
tools/probe on a console. host.c data_free checks that the module names nothing of its own at the control block.
If the game's code at any of phoned's places is not the expected one, nothing is written to the game.
Not tested on a console yet.
