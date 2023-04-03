        .text
        .globl testmulthree

testmulthree:
        pushl   %ebp
        movl    %esp, %ebp
        pushfl
        movl    8(%ebp),%ebx
        push    %ebx
        movl    12(%ebp),%ecx
        push    %ecx
        movl    16(%ebp),%edx
        push    %edx
        call    multhree
        popl    %ebx
        popl    %ecx
        popl    %edx
        popfl
        movl    (%esp),%ebp
        add     $4,%esp
        ret