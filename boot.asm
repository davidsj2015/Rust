section .multiboot
align 4
    dd 0x1BADB002              ; Magic number Multiboot
    dd 0x00                    ; Flags
    dd -(0x1BADB002 + 0x00)    ; Checksum

section .text
global _start
extern kernel_main

_start:
    cli                        ; Deshabilitar interrupciones temporalmente
    mov esp, stack_top         ; Configurar la pila (stack)
    call kernel_main           ; Llamar a tu núcleo en C
.hang:
    hlt                        ; Detener CPU en bucle seguro
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384                 ; 16 KB de pila inicial
stack_top:
