# Inventory

So if we open the pcap in wireshark we see there are only 26 requests. We can follow the udp stream and we will get a big chunck of data. the relevant one is this one at the end:
```h
0b.....public.U..
......0J0H..+......Y.....8VDQzQ1RGe3NubXBfcHIxdjR0M19lbnQzcnByMXMzXzAxZF9sMzRrfQ==
```

It has a base64 string in it: `8VDQzQ1RGe3NubXBfcHIxdjR0M19lbnQzcnByMXMzXzAxZF9sMzRrfQ==`
If we decode it we get random bytes and not the flag.
the trick is to know that a base64 string must be a multiple of 4 and the len of the string `8VDQzQ1RGe3NubXBfcHIxdjR0M19lbnQzcnByMXMzXzAxZF9sMzRrfQ==` is 57.
So we can remove the first character and get this string of lenght 56 `VDQzQ1RGe3NubXBfcHIxdjR0M19lbnQzcnByMXMzXzAxZF9sMzRrfQ==`.

Decoding it we get the flag.

flag: `T43CTF{snmp_pr1v4t3_ent3rpr1s3_01d_l34k}`