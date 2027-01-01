# cherryOS a simple Operation System for Raspberry Pi


# Part 01: Setting up the Development Environment
`sudo apt install gcc-arm-none-eabi`
`sudo apt install qemu-system-arm && qemu-system-arm --version`

# PART 02: Compiling and Running

To compile this code for the VM, we must run the following commands:

`
arm-none-eabi-gcc -mcpu=cortex-a7 -fpic -ffreestanding -c boot.S -o boot.o
arm-none-eabi-gcc -mcpu=cortex-a7 -fpic -ffreestanding -std=gnu99 -c kernel.c -o kernel.o -O2 -Wall -Wextra
arm-none-eabi-gcc -T linker.ld -o cherryos.elf -ffreestanding -O2 -nostdlib boot.o kernel.o
`
The first two commands compile boot.S and kernel.c into object code, respectively. The second links those object files into an executable elf file.

-mcpu=cortex-a7 means that the target ARM cpu is the cortex-a7, which is what the raspberry pi model 2 has, and what our VM emulates. -fpic means create position independent code. This means that references to any function, variable, or symbol should be done relative to the current instruction, and not by an absolute address. -ffreestanding means that gcc cannot depend on libc being availible at runtime, and that there may not be a main function as an entry point. -nostdlib indicates to the linker that it should not try to link in libc, which it will do by default.

To run the code in the VM, execute this command:
`qemu-system-arm -m 1024 -M raspi2b -serial stdio -kernel cherryos.elf`

# PART 03: Getting a shell(7 milestones)
## 1. Exceptions
  writing a puthex, the vector tablem VBAR_EL1 setup and a C handler that prints ESR/ELR/FAR
## 2. Interrupts and timer
## 3. Page allocator
## 4. MMU
## 5. Scheduler
## 6. User mode and syscalls
## 7. Loader, files and the shell
