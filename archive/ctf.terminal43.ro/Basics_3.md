# Basics 3

In this ctf if we inspect the page source code we get:
```js
<!DOCTYPE html>
<html>
<body>

<h2>Basics 3</h2>


<img src = "/files/images/CTFs.png">

</body>
</html>
```

So we can try putting the `/files/images/CTFs.png` in path.
We get the image.
So I decided to see if directory listing is on by putting just `/files/`. I got the respons and I saw that in `/files/` there is a second directory named `Other`.
If I listed `/files/Others/` I got that it has a file named `flag.txt`.

So to get the flag I put `/files/Others/flag.txt`

flag: `T43CTF{Directory_listing_on}`