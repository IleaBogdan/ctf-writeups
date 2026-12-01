# The Elves' Advent Calendar

In this ctf we have a website with and adevent calendar.
We can open each box from 1 to 24, but not the 25 box.

When we try to open the 25 box we get a message that tells us what our local time is.
So from here we can assume we need to modify how the server gets the local time of our browser.

In burp I got this request:
```js
GET /api/door/25 HTTP/1.1
Host: chal-24236.ctf.t43.ro
User-Agent: Mozilla/5.0 (X11; Ubuntu; Linux x86_64; rv:160.0) Gecko/20100101 Firefox/160.0
Accept: */*
Accept-Language: en-US,en;q=0.9
Accept-Encoding: gzip, deflate, br
Connection: keep-alive
Cookie: chal_token=MjM4NQ.aw7YYQ.ZRfTlquJiNxfOkPv5OwI94GAoZs; tz_offset=120
Priority: u=0
```

By looking at it and trying to put in the `Date` header I got nothing.  
Until I saw the cookies.  
`tx_offset` is what got my attention. I deduced that TZ comes from timezone since I was getting in the reponse this:
```json
{
    "door": 25, 
    "local_time": "2026-12-01 16:38", 
    "tz_offset_min": 120, 
    "open": false, 
    "message": "Door 25 only opens on December 25th. Your local time is 2026-12-01 16:38."
}
```

So we just need to set a timezone offset in minutes that would trick the server into thinking we are on 25 december 2026.

My value was `35000` and it tricked it into thinking my date and time are: `2026-12-25 21:54`

flag: `T43CTF{s4nt4_c0m3s_34rly_1n_y0ur_t1m3z0n3}`