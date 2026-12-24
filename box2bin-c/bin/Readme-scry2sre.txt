scry2sre by Floomatic Labs

~~ What it is ~~
scry2sre is a command line utility for converting UST PRO .scry files back into .sre.
Previously, this script had been written in Python, but the keyfind algorithm was dependent on the structure of the S-record consisting only of one type of record (S3) and with multiple types of records, this causes a lot of false positives.  A fix was developed, but what the author hadn't realized is that bitwise operations in Python are, for whatever reason, unreasonably slow.  So it occurred to her that writing a port of that script in C that could run the conversion instantly would be more productive than distributing an update to an already inferior program.  

~~ How it works ~~
A .scry file is a normal S-record file of the likes used by OptiFlash or FWEditor which has been run through a basic XOR cipher consisting of an arbitrary 19-byte key of hexadecimal values.  It's unknown how this key is calculated to begin with, but it can easily be reversed because each byte in normal S-record data falls within one of 19 possible values.  Since this range is so small, it's trivial (very fast) to bruteforce a value for each key position until the result consists only of bytes within the acceptable range.

~~ Usage ~~
The program is designed to be bone dead simple (i.e. "for dummies").  It accepts only the input .scry as an argument, nothing more.  This means you can drag and drop a .scry file onto the .exe and it will spit out the decrypted .sre automatically without having to open the command line.  
Example commands for acceptable argument formatting:
scry2sre your_file_here.scry
scry2sre C:\firmware\samsung\e720\e730.scry
scry2sre "..\cuddle party 2004\e800.scry"
scry2sre N:\BabysFirstLeakedSourceCode\SAAASUNG.crow.real
scry2sre [