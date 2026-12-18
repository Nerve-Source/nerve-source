;
; NEED TO IMPLEMENT Cpuid64 IN HERE!!!
;

; GOOD ENOUGH... THIS NEEDS TO BE TESTED
.code
Cpuid64 PROC
    push rbx

    mov r9, rcx
    mov eax, [r9]
    mov ebx, [r9 + 4]
    mov ecx, [r9 + 8]
    mov edx, [r9 + 12]

    cpuid

    mov [r9], eax
    mov [r9 + 4], ebx
    mov [r9 + 8], ecx
    mov [r9 + 12], edx

    pop rbx
    ret

Cpuid64 ENDP

END
