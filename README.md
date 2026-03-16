# Operating System — Kernel C++/ASM

Ce dépôt implémente un **kernel minimal bare-metal** en **C++ + assembleur x86 (NASM)**,
chargeable via un bootloader compatible **Multiboot v1** (ex: GRUB).

## Contenu

- `src/boot.asm` : point d'entrée assembleur (`_start`), stack et appel de `kernel_main`.
- `src/kernel.cpp` : logique noyau C++, terminal VGA texte et boucle `hlt`.
- `include/vga.hpp` : API du terminal VGA.
- `linker.ld` : script d'édition de liens (adresse de chargement à 1 MiB).
- `Makefile` : build de `build/kernel.elf`.

## Build

```bash
make
```

Sortie attendue :
- `build/kernel.elf`

## Exécution (si QEMU installé)

```bash
make run
```

## Notes techniques

- Compilation en mode freestanding (`-ffreestanding`, `-nostdlib`).
- Cible 32 bits x86 (`-m32`, `elf_i386`).
- Écriture directe dans le buffer VGA (`0xB8000`).
