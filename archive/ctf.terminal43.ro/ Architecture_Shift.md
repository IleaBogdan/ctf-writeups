# Architecture Shift 

For this the intended solution was to call the `printFlag` function and set some parameters for it to make the if's pass.
However I found an unintended solution and managed to take RCE of the instance to get the flag.

I put the 2 solutions. (First the intended one and then my solution)

Exploit:
![exploit](Architecture_Shift-exploit.py)

We use `0x4011CA` address that is in the `printFlag` function and not `printFlag` function directly since we can't set the params from the function to not have the jumps of the files.
```assembly
0x401196 <printFlag>:	    endbr64
0x40119a <printFlag+4>:	    push   rbp
0x40119b <printFlag+5>:	    mov    rbp,rsp
0x40119e <printFlag+8>:	    sub    rsp,0x10
0x4011a2 <printFlag+12>:	mov    QWORD PTR [rbp-0x8],rdi
0x4011a6 <printFlag+16>:	mov    QWORD PTR [rbp-0x10],rsi
0x4011aa <printFlag+20>:	movabs rax,0xbabefacebabeface
0x4011b4 <printFlag+30>:	cmp    QWORD PTR [rbp-0x8],rax ; this jump here
0x4011b8 <printFlag+34>:	jne    0x4011d4 <printFlag+62>
0x4011ba <printFlag+36>:	movabs rax,0xdeadbeefdeadbeef
0x4011c4 <printFlag+46>:	cmp    QWORD PTR [rbp-0x10],rax ; and this jump here
0x4011c8 <printFlag+50>:	jne    0x4011d4 <printFlag+62>
0x4011ca <printFlag+52>:	mov    edi,0x402008
0x4011cf <printFlag+57>:	call   0x401070 <puts@plt>
0x4011d4 <printFlag+62>:	nop
0x4011d5 <printFlag+63>:	leave
0x4011d6 <printFlag+64>:	ret
```

Unintended solution:
![exploit](Architecture_Shift-exploit-unintended.py)

(For the offsets I used libc.rip)

flag: `T43CTF{61b8276e310e1987b43b9f8b0785d995eb8a90b9ff8b54df8c8ad7b16384615d}`