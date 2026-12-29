; The control block (CTL): RAM shared by phoned and the caves. It sits in the free end of libSceNpCppWebApi.prx's data
; mapping (the module whose code end holds our code space, spring.inc): in this game update its RW page is
; 0x80790000..0x80794000, not 0 up to 0x8079010d on a console; host.c data_free looks through the module's code for
; anything of its own from CTL_VA up, before the first write.
; (Before 0.2.3 it was at 0xE7C2000 in the eboot's bss, which is the game's own table of 4-float values: issue #8.)
; Above 2 GB, so the caves reach it RIP-relative: CTL is written from the file's start ($$), so DEFAULT REL makes every
; [CTL+...] relative; game addresses stay plain numbers (absolute). Include after THIS_ORG is defined.
CTL_VA  equ 0x80792000       ; 0x1080 bytes, to 0x80793080
CTL     equ $$ + (CTL_VA - THIS_ORG)
