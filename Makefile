# $@ = target file
# $< = first dependency
# $^ = all dependencies

vpath %.asm boot kernel cpu
vpath %.bin bin
vpath %.c kernel drivery cpu stdlib
vpath %.cpp kernel drivery cpu stdlib
vpath %.o obj

ASM_SOURCES = $(wildcard kernel/*.asm drivery/*.asm cpu/*.asm)
C_SOURCES = $(wildcard kernel/*.c drivery/*.c cpu/*.c stdlib/*.c)
CXX_SOURCES = $(wildcard kernel/*.cpp drivery/*.cpp cpu/*.cpp stdlib/*.cpp)
HEADERS = $(wildcard kernel/*.h kernel/*.hpp drivery/*.h drivery/*.hpp cpu/*.h cpu/*.hpp)
# Nice syntax for file extension replacement
OBJ = $(notdir $(ASM_SOURCES:.asm=.o)) $(notdir $(C_SOURCES:.c=.o)) $(notdir $(CXX_SOURCES:.cpp=.o))

# Change this if your cross-compiler is somewhere else
GXX = /usr/local/i386elfgcc/bin/i386-elf-g++
GCC = /usr/local/i386elfgcc/bin/i386-elf-gcc
GDB = /usr/local/i386elfgcc/bin/i386-elf-gdb
# -g: Use debugging symbols in gcc
CFLAGS = -g -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror
CXXFLAGS = $(CFLAGS)

# First rule is run by default
c:
	rm -rf bin/*.bin obj/*.o elf/*.elf *.elf rozlozeny_kod/*.elf
	make run
run: os-image.bin
	qemu-system-i386 -drive file=bin/os-image.bin,if=floppy,format=raw

s:
	make c CFLAGS="$(CFLAGS) -O3" CXXFLAGS="$(CFLAGS)"

os-image.bin: bootsect.bin kernel.bin
	cat $(addprefix bin/,$^) > bin/os-image.bin

# '--oformat binary' deletes all symbols as a collateral, so we don't need
# to 'strip' them manually on this case
kernel.bin: kernel_entry.o ${OBJ}
	i386-elf-ld -o bin/$@ -T ld/linker.ld $(addprefix obj/,$^) --oformat binary

# Used for debugging purposes
kernel.elf: kernel_entry.o ${OBJ}
	i386-elf-ld -o elf/$@ -T ld/linker.ld $(addprefix obj/,$(notdir $^))

# Open the connection to qemu and load our kernel-object file with symbols
d: os-image.bin kernel.elf
	qemu-system-i386 -S -s -fda bin/os-image.bin &
	${GDB} -ex "target remote localhost:1234" -ex "symbol-file elf/kernel.elf"

# Generic rules for wildcards
# To make an object, always compile from its .c
%.o: %.c ${HEADERS}
	${GCC} ${CFLAGS} -ffreestanding -c $< -o obj/$@

%.o: %.cpp ${HEADERS}
	${GXX} ${CXXFLAGS} -ffreestanding -c $< -o obj/$@

%.o: %.asm
	nasm $< -f elf -o obj/$@

%.bin: %.asm
	nasm $< -f bin -o bin/$@

#c:
#	rm -rf bin/*.bin rozlozeny_kod/*.dis obj/*.o elf/*.elf *.elf
#	rm -rf kernel/*.o boot/*.bin drivery/*.o boot/*.o
#	make run
