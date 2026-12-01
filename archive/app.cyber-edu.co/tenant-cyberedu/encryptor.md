# encryptor

If we take a look in the decompiled binary we can see that in main there are 3 function calls made (functions made by the developer and not native functions to C).

The first one has the purpose to read the encrypted flag from a file.
The second one takes some string v9 and xors each character of it with the character B.
The last one encrypts the input from the user using the v9 string.

After that main checks if the encrypted input and the encrypted flag are the same.
Since the encrypted input is encrypted using xor we can simply apply the xor on the encrypted flag and get the expected input.

I made a C++ code that would solve this ctf:
![solve.cpp](encryptor-solve.cpp)

flag: `CTF{bf58f50e66f957ba73a0f064706271f51c68aefdca67685365ce3ac37df17be5}`