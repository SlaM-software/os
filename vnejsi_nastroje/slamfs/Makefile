c:
	g++ src.cpp -o program
	cp ../bin/os-image.bin image.bin
	./program
	xxd -l 1024 image.bin

r:
	qemu-system-i386 -drive file=image.bin,if=floppy,format=raw
