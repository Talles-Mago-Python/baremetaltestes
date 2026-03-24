# 1. Compilar o Bootloader (Setor 1)
# Continua sendo um binário puro de 512 bytes
nasm -f bin boot.asm -o boot.bin

# 2. Compilar o "Trampolim" do Kernel (Assembly)
# Mudamos de '-f bin' para '-f elf', pois o linker precisa entender os símbolos
nasm -f elf32 kernel.asm -o kernel_entry.o

# 3. Compilar o Kernel em C
# -m32: gera código de 32 bits
# -ffreestanding: avisa que não existe uma biblioteca padrão (stdio.h, etc)
# -c: apenas compila, não tenta criar um executável final ainda
gcc -m32 -ffreestanding -fno-pic -c kernel.c -o kernel.o
gcc -m32 -ffreestanding -fno-pic -c vga.c -o vga.o
gcc -m32 -ffreestanding -fno-pic -c lib.c -o lib.o
gcc -m32 -ffreestanding -fno-pic -c keyboard.c -o keyboard.o
gcc -m32 -ffreestanding -fno-pic -c shell.c -o shell.o

# 4. Linkar (Juntar) o Assembly e o C
# -o: arquivo de saída
# -Ttext 0x8000: diz ao linker que o código começa no endereço 0x8000
# --oformat binary: transforma o resultado final em um binário puro (sem cabeçalhos ELF)
# --entry: diz ao linker qual é o ponto de entrada (evita o aviso de _start)
ld -m elf_i386 -o kernel.bin -Ttext 0x8000 --entry start_kernel kernel_entry.o kernel.o  keyboard.o  vga.o lib.o shell.o --oformat binary

# 5. Criar a imagem final do SO
cat boot.bin kernel.bin > os-image.bin

# Limpeza
rm boot.bin kernel_entry.o kernel.o kernel.bin vga.o lib.o keyboard.o shell.o

echo "Compilação concluída com sucesso!"
qemu-system-x86_64 -drive format=raw,file=os-image.bin