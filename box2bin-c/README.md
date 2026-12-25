# box2bin (C ports)

## scry2sre  

### What it is  

scry2sre is a command line utility that converts UST PRO .scry files back into .sre.  
Previously, this script had been written in Python, but the keyfind algorithm was dependent on the structure of the S-record consisting only of records with a fixed size, and in flash files that have multiple different sizes of records, this causes a lot of false positives.  A fix was developed, but what the author hadn't realized is that bitwise operations in Python are, for whatever reason, unreasonably slow.  So it occurred to her that writing a port of that script in C that could run the conversion instantly would be more productive than distributing an update to an already inferior program.  

### How it works  
A .scry file is a normal S-record file of the likes used by OptiFlash or FWEditor with the key difference being it has been run through a basic XOR cipher consisting of an arbitrary 19-byte key of 18 hexadecimal ASCII values (plus one seemingly random value).  It's unknown how this key is calculated to begin with, but it can easily be reversed because each byte in normal S-record data falls within one of 20 possible values - hex 0-F, "S", CR, LF, space.  Since this range is so small, it's trivial (very fast) to bruteforce a value for each key position until each byte at n\*19+keyidx consists only of bytes within the aforemetioned range.  

### Usage  
The program is designed to be bone dead simple (i.e. "for dummies").  It accepts only the input .scry as an argument, nothing more.  This means you can drag and drop your input file onto the .exe and it will spit out the decrypted .sre in the same folder automatically without having to summon it from the command prompt, but it goes without saying you have the option to go about your business the old-school way if you desire.  
Example commands of acceptable argument formatting:  
> scry2sre your_file_here.scry  

> scry2sre C:\firmware\samsung\e720\e730.scry  

> scry2sre "..\cuddle party 2004\e800.scry"  

> scry2sre N:\BabysFirstLeakedSourceCode\SAAASUNG.crow.real  

> scry2sre [  
