c:
	g++ slamfs_disk.cpp -o slamfs_disk
	cp /home/martin/os/bin/os-image.bin /home/martin/os/bin/disk.bin
#	xxd -l 1024 ../bin/os-image.bin

r:
	qemu-system-i386 -drive file=../bin/os-image.bin,if=floppy,format=raw
