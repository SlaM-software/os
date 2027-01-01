# $@ = target file
# $< = first dependency
# $^ = all dependencies

vpath %.asm boot kernel cpu
vpath %.bin bin
vpath %.c kernel drivery cpu stdlib
vpath %.cpp kernel drivery cpu stdlib
vpath %.o obj

ASM_SOURCES = $(wildcard kernel/*.asm drivery/*.asm cpu/*.asm)
C_SOURCES = $(wildcard kernel/*.c drivery/*.c drivery/disk/*.c cpu/*.c stdlib/*.c)
CXX_SOURCES = $(wildcard kernel/*.cpp drivery/*.cpp drivery/disk/*.cpp cpu/*.cpp stdlib/*.cpp)
HEADERS = $(wildcard kernel/*.h kernel/*.hpp drivery/*.h drivery/*.hpp drivery/disk/*.h drivery/disk/*.hpp cpu/*.h cpu/*.hpp)
# Nice syntax for file extension replacement
OBJ = $(addprefix obj/,$(ASM_SOURCES:.asm=.o)) $(addprefix obj/,$(C_SOURCES:.c=.o)) $(addprefix obj/,$(CXX_SOURCES:.cpp=.o))

# Change this if your cross-compiler is somewhere else
GXX = i386-elf-g++
GCC = i386-elf-gcc
GDB = i386-elf-gdb
# -g: Use debugging symbols in gcc
CFLAGS = -g -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror
CXXFLAGS = $(CFLAGS)

# First rule is r by default
r: os-image.bin
	qemu-system-i386 -drive file=bin/os-image.bin,if=ide,format=raw -no-reboot -no-shutdown

c:
	rm -rf bin/* obj/* elf/*.elf *.elf rozlozeny_kod/*.elf
	make vn
	make os-image.bin
	make r

vn:
	make -C ./vnejsi_nastroje/ c

s:
	make c CFLAGS="$(CFLAGS) -O3" CXXFLAGS="$(CFLAGS)"

os-image.bin: bin/boot/bootsect.bin bin/kernel.bin
#	cat $(addprefix bin/,$^) > bin/os-image.bin
	cat bin/boot/bootsect.bin > bin/os-image.bin
	dd if=/dev/zero bs=512 count=1 >> bin/os-image.bin
	cat bin/kernel.bin >> bin/os-image.bin
	IMAGE_SIZE=$$(stat -c%s bin/os-image.bin); \
	PADDED_SIZE=$$(( (IMAGE_SIZE + 511) / 512 * 512 )); \
	PADDING=$$(( PADDED_SIZE - IMAGE_SIZE )); \
	dd if=/dev/zero bs=1 count=$$PADDING >> bin/os-image.bin 2>/dev/null; \
	truncate -s 67108865 bin/os-image.bin; \
	./vnejsi_nastroje/slamfs_disk $$PADDED_SIZE

# '--oformat binary' deletes all symbols as a collateral, so we don't need
# to 'strip' them manually on this case
bin/kernel.bin: obj/kernel_entry.o ${OBJ}
	i386-elf-ld -o $@ -T ld/linker.ld $^ --oformat binary

# Used for debugging purposes
elf/kernel.elf: obj/kernel_entry.o ${OBJ}
	i386-elf-ld -o $@ -T ld/linker.ld $^

# Open the connection to qemu and load our kernel-object file with symbols
d: os-image.bin kernel.elf
	qemu-system-i386 -S -s -drive file=bin/os-image.bin,if=ide,format=raw -no-reboot -no-shutdown -d int,cpu_reset,guest_errors -D qemu.log &
	${GDB} -ex "target remote localhost:1234" -ex "symbol-file elf/kernel.elf"

# Generic rules for wildcards
# To make an object, always compile from its .c
obj/%.o: %.c ${HEADERS}
	@mkdir -p $(dir $@)
	${GCC} ${CFLAGS} -ffreestanding -c $< -o $@

obj/%.o: %.cpp ${HEADERS}
	@mkdir -p $(dir $@)
	${GXX} ${CXXFLAGS} -ffreestanding -c $< -o $@

obj/%.o: %.asm
	@mkdir -p $(dir $@)
	nasm $< -f elf -o $@

bin/%.bin: %.asm
	@mkdir -p $(dir $@)
	nasm $< -f bin -o $@

#c:
#	rm -rf bin/*.bin rozlozeny_kod/*.dis obj/*.o elf/*.elf *.elf
#	rm -rf kernel/*.o boot/*.bin drivery/*.o boot/*.o
#	make r
