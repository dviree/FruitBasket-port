BITS 64
DEFAULT REL                  ; [CTL+...] RIP-relative (ctl.inc); plain game addresses stay absolute
%define THIS_ORG SPRING
%include "ctl.inc"
; Hook springboards: see spring.inc. Entry i: count in, run the hook's code if enabled (it comes back to the tail), count
; out, the site's displaced instructions, back to the game. Flags are dead at every site (prologues; WK: the cave always
; clobbered them). FROZEN: host.c refuses to adopt an entry with other bytes (a game restart installs a new one).
%include "spring.inc"
ORG SPRING
%macro ENTER 3               ; index, the hook's code, label
%3:
    lock inc dword [SBIN+%1*4]
    cmp dword [SBEN+%1*4], 0
    je %3.tail
    jmp %2
    times SB_TAIL-($-%3) db 0xcc
%3.tail:
    lock dec dword [SBIN+%1*4]
%endmacro
ENTER 0, NT_BODY, nt         ; notify 0x707b990: push rbp; mov rbp, rsp; push r15
    push rbp
    mov rbp, rsp
    push r15
    jmp 0x707b990+6
    times 0x40-($-nt) db 0xcc
ENTER 1, LOAD_BODY, load     ; load 0x1e6c490: the same prologue
    push rbp
    mov rbp, rsp
    push r15
    jmp 0x1e6c490+6
    times 0x40-($-load) db 0xcc
ENTER 2, EV_BODY, ev         ; event 0x36643f0: the same prologue
    push rbp
    mov rbp, rsp
    push r15
    jmp 0x36643f0+6
    times 0x40-($-ev) db 0xcc
ENTER 3, WK_BODY, wk         ; walker 0x1e5b1fc: mov byte [rbp-0x2a5], 1
    mov byte [rbp-0x2a5], 1
    jmp 0x1e5b1fc+7
    times 0x40-($-wk) db 0xcc
