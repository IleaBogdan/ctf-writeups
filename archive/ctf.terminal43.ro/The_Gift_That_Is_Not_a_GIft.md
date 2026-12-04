# The Gift That Is Not a Gift 

The ctf gives us a `.docs` file.
By simply looking at it I didn't get anywhere.
So I remembered that I can unzip a docs file and get it's content.

After doing so I got some folders and the xml that produces the word document.
After looking at the content of the files, the file `docProps/custom.xml` draw my attention.
```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Properties xmlns="http://schemas.openxmlformats.org/officeDocument/2006/custom-properties" xmlns:vt="http://schemas.openxmlformats.org/officeDocument/2006/docPropsVTypes">
<property fmtid="{D5CDD505-2E9C-101B-9397-08002B2CF9AE}" pid="2" name="CardTheme"><vt:lpwstr>dancing-reindeer</vt:lpwstr></property>
<property fmtid="{D5CDD505-2E9C-101B-9397-08002B2CF9AE}" pid="3" name="CardInit"><vt:lpwstr>powershell.exe -nop -w hidden -enc JABFAHIAcgBvAHIAQQBjAHQAaQBvAG4AUAByAGUAZgBlAHIAZQBuAGMAZQAgAD0AIAAnAFMAaQBsAGUAbgB0AGwAeQBDAG8AbgB0AGkAbgB1AGUAJwAKACMAIABLAHIAYQBtAHAAdQBzACAAdwBhAHMAIABoAGUAcgBlAC4AIABOAGkAYwBlACAAawBpAGQAcwAgAGcAZQB0ACAAbgBvAHQAaABpAG4AZwAuACAARQB2AGUAcgB5AG8AbgBlACAAZQBsAHMAZQAgAGcAZQB0AHMAIABjAG8AYQBsAC4ACgAkAGsAIAA9ACAAWwBUAGUAeAB0AC4ARQBuAGMAbwBkAGkAbgBnAF0AOgA6AEEAUwBDAEkASQAuAEcAZQB0AEIAeQB0AGUAcwAoACcASwByADQAbQBwAHUAcwAnACkACgAkAGMAIAA9ACAAWwBiAHkAdABlAFsAXQBdACgAMwAxACwANwAwACwANwAsADQANgAsADMANgAsADUAMQAsADgALAAzADgALAA2ADUALAA3ADAALAAzADEALAA5ACwANAAyACwAMQA2ACwAMwA1ACwAMAAsADUALAAzADAALAA0ACwAMgA0ACwANwAxACwANQA2ACwANAA1ACwAOAAyACwAMwAxACwANgA0ACwAMgA0ACwANAA0ACwAMwAyACwAMAAsADAALAAwACwAMAAsADAALAAwACwAMgAwACwAMgAsADQALAAyADYALAA2ADcALAA3ACwAMAAsADMANQAsADYANQAsADgAOAAsADEALAAxADMAKQAKACQAcAAgAD0AIABmAG8AcgAgACgAJABpACAAPQAgADAAOwAgACQAaQAgAC0AbAB0ACAAJABjAC4ATABlAG4AZwB0AGgAOwAgACQAaQArACsAKQAgAHsAIAAkAGMAWwAkAGkAXQAgAC0AYgB4AG8AcgAgACQAawBbACQAaQAgACUAIAAkAGsALgBMAGUAbgBnAHQAaABdACAAfQAKACQAcwAgAD0AIABbAFQAZQB4AHQALgBFAG4AYwBvAGQAaQBuAGcAXQA6ADoAQQBTAEMASQBJAC4ARwBlAHQAUwB0AHIAaQBuAGcAKABbAGIAeQB0AGUAWwBdAF0AJABwACkACgBOAGUAdwAtAEkAdABlAG0AIAAtAFAAYQB0AGgAIAAnAEgASwBDAFUAOgBcAFMAbwBmAHQAdwBhAHIAZQBcAE4AbwByAHQAaABQAG8AbABlACcAIAAtAEYAbwByAGMAZQAgAHwAIABPAHUAdAAtAE4AdQBsAGwACgBTAGUAdAAtAEkAdABlAG0AUAByAG8AcABlAHIAdAB5ACAALQBQAGEAdABoACAAJwBIAEsAQwBVADoAXABTAG8AZgB0AHcAYQByAGUAXABOAG8AcgB0AGgAUABvAGwAZQAnACAALQBOAGEAbQBlACAAJwBTAGwAZQBpAGcAaABLAGUAeQAnACAALQBWAGEAbAB1AGUAIAAkAHMACgA=</vt:lpwstr></property>
</Properties>
```

So this executes some powershell commands, something a regular doc shouldn't do.
I decoded the string from base64 and got this:
```powershell
$ErrorActionPreference = 'SilentlyContinue'
# Krampus was here. Nice kids get nothing. Everyone else gets coal.
$k = [Text.Encoding]::ASCII.GetBytes('Kr4mpus')
$c = [byte[]](31,70,7,46,36,51,8,38,65,70,31,9,42,16,35,0,5,30,4,24,71,56,45,82,31,64,24,44,32,0,0,0,0,0,0,20,2,4,26,67,7,0,35,65,88,1,13)
$p = for ($i = 0; $i -lt $c.Length; $i++) { $c[$i] -bxor $k[$i % $k.Length] }
$s = [Text.Encoding]::ASCII.GetString([byte[]]$p)
New-Item -Path 'HKCU:\Software\NorthPole' -Force | Out-Null
Set-ItemProperty -Path 'HKCU:\Software\NorthPole' -Name 'SleighKey' -Value $s
```

So I rewote the code in python (the relevant part only) and got the flag.
```python
key = b'Kr4mpus'
c = bytes([31,70,7,46,36,51,8,38,65,70,31,9,42,16,35,0,5,30,4,24,71,56,45,82,31,64,24,44,32,0,0,0,0,0,0,20,2,4,26,67,7,0,35,65,88,1,13])
print(bytes(a ^ key[i % len(key)] for i, a in enumerate(c)).decode('ascii'))
```


flag: `T43CTF{m3rry_chr1stm4s_fr0m_kr4mpus_p0w3rsh3ll}`