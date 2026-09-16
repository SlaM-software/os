all:
	g++ src.cpp -o program
	cp ../bin/os-image.bin image.bin
	./program
#	xxd image.bin

run:
	qemu-system-i386 -drive file=image.bin,if=floppy,format=raw
