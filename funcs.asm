section .data
    half dq 0.5
    three dq 3.0
    twopfive dq 2.5
    ninepfive dq 9.5
    five dq 5.0

section .text
global f1
f1: ;f1(x) = 3 * (0.5 / (x + 1) + 1)
    push ebp
    mov ebp, esp
    
    fld qword[ebp+8]
    fld1
    faddp ;x+1
    fdivr qword[half] ;(0.5)/(x+1)
    fld1
    faddp
    fmul qword[three] ; f1(x)
    
    mov esp, ebp
    pop ebp
    ret
    
global f2
f2: ;f2(x) = 2.5x - 9.5
    push ebp
    mov ebp, esp
    
    fld qword[ebp+8]
    fmul qword[twopfive]
    fsub qword[ninepfive]
    
    mov esp, ebp
    pop ebp
    ret
    
global f3
f3: ;f3(x) = 5 / x
    push ebp
    mov ebp, esp
    
    fld qword[ebp+8]
    fdivr qword[five]
    
    mov esp, ebp
    pop ebp
    ret    