# Basics 2

We get this hint in the ctf:
```
This website is accesible only by Minix NEO X5
```
I google on the internet what `Minix NEO X5` is and got that it is **`MiniX NEO X5 is a revolutionary smart media hub based on a Dual-Core ARM Cortex-A9 processor with Quad-Core Mali-400 GPU, and the latest Android 4.2 OS. NEO X5 redefines the concept of personal computing, providing an interactive media experience like never before.`**

So I looked for user agents from it and got to this website. 
https://whatmyuseragent.com/device/minix/neo-x5

I put the `Mozilla/5.0 (Linux; U; Android 4.2.2; sv-se; NEO-X5-116A Build/JDQ39) AppleWebKit/534.30 (KHTML, like Gecko) Version/4.0 Safari/534.30` user agent in the burp request and got the flag.

flag: `T43CTF{UserAgent_whitelist}`