dmpcocobin:  Hex dump segments of Coco DECB bin file

```
SYNOPSIS
	dmpcocobin [OPTION]... [FILE]

DESCRIPTION
	Hex dump contents of Coco DECB bin file to standard output.

With no FILE, or when FILE is -, read standard input.

	-a, exclude ascii
	-x, exclude hex

EXAMPLES
	dmpcocobin < foo.bin

		Output segment headers followed hex dump of segments from foo.bin 
 
	dmpcocobin -a -x hello.bin

		Output segment headers only from hello.bin
```

Build on linux: `make dmpcocobin`
Build on windows: `cl dmpcocobin.cpp`
