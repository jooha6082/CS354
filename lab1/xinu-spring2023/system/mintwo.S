        .text
        .globl mintwo

mintwo:
        pushl   %ebp
        movl    %esp,%ebp
        pushfl
        pushl   %ebx
        movl    8(%ebp),%eax
        movl    12(%ebp),%ebx
        cmp     %eax,%ebx
        jl minimum
        jmp returning

minimum:
        movl    %ebx,%eax
        jmp      returning

returning: 
        popl    %ebx
        popfl
        movl    (%esp), %ebp
        add     $4, %esp
        ret