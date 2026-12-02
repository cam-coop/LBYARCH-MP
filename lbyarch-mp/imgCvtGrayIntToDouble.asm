section .text
bits 64
default rel

global imgCvtGrayIntToDouble

imgCvtGrayIntToDouble:

    ; rcx <- height
    ; rdx <- width
    ; r8 <- in
    ; r9 <- out
    
    ; multiply height and width
    imul ecx, edx
    
    xor rdx, rdx ; initialize index to 0
    
    mov r11, 255
    cvtsi2sd xmm1, r11
    
    .convert:
    xor r10, r10
    mov r10b, [r8 + rdx]
    cvtsi2sd xmm0, r10
    divsd xmm0, xmm1  
    movsd [r9 + rdx * 8], xmm0
    inc rdx
    loop .convert
  
  
    ret

