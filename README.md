# KFS_1 — Kernel From Scratch

Kernel i386 minimal, bootable via GRUB (protocole **Multiboot v1**), qui affiche `42`
à l'écran. Écrit « from scratch » : pas de système d'exploitation en dessous, pas de
libc. Le projet contient la partie **obligatoire** (mandatory) + les **6 bonus**.

---

## Build & run

```sh
make           # compile tout et fabrique l'ISO bootable (kernel.iso)
make run       # lance l'ISO dans QEMU (GRUB -> kernel), le vrai scénario de boot
make re        # rebuild complet (fclean + all)
make clean     # efface build/
make fclean    # efface build/ + l'ISO
```

Dépendances : `gcc` (multilib 32 bits), `nasm`, `ld`, `grub2-mkrescue`, `qemu-system-i386`.

### Arborescence

```
src/boot.asm      # point d'entrée ASM (NASM) : header multiboot + pile + call kernel_main
src/kernel.c      # kernel_main : init écran + "42" + boucle clavier / écrans multiples
src/vga.c         # driver écran VGA (0xB8000) : scroll, couleurs, curseur, écrans multiples
src/keyboard.c    # driver clavier (polling) : lecture ports + table scancode -> caractère
src/printk.c      # affichage formaté (ft_printk) porté depuis ft_printf
src/kstring.c     # helpers maison sans libc : k_strlen, k_strcmp, k_memset, k_memcpy
include/*.h       # prototypes (vga, keyboard, printk, kstring)
linker.ld         # script de l'éditeur de liens (chargement à 1 Mo, .multiboot en tête)
grub.cfg          # config GRUB (multiboot /boot/kernel.bin)
Makefile          # build + iso + run
```

---

## MANDATORY — la partie obligatoire

Le but visible est simple (afficher `42`), mais le mandatory c'est **toute la chaîne
correcte** qui permet à ce `42` d'apparaître. La voici de bout en bout.

### Le chemin complet : de la mise sous tension au `42`

```
BIOS -> GRUB -> [vérifie le header multiboot] -> charge le kernel à 1 Mo
     -> saute à _start (ASM) -> monte la pile -> call kernel_main (C)
     -> écrit dans la mémoire vidéo 0xB8000 -> "42" s'affiche
```

Deux moments à ne jamais confondre :
- **à la compilation** : `nasm`/`gcc` font les `.o`, puis **`ld` (le linker) les relie**
  et fixe les adresses selon `linker.ld` → un fichier `kernel.bin`. On emballe ensuite
  `kernel.bin` + GRUB dans `kernel.iso`.
- **à l'exécution** : GRUB charge le `.bin` en RAM et le CPU l'exécute.

### 1. `src/boot.asm` — le premier code exécuté

Écrit en **NASM** (syntaxe Intel). Trois rôles :
- **section `.multiboot`** : les 3 valeurs (MAGIC, FLAGS, CHECKSUM) que GRUB cherche
  pour reconnaître un kernel (voir la notion ci-dessous).
- **section `.bss`** : réserve **16 Ko de pile** (`resb 16384`). Personne ne prépare de
  pile pour nous (pas d'OS) : on la crée ici.
- **section `.text`** : `_start` fait `mov esp, stack_top` (installe le pointeur de pile,
  indispensable avant tout `call`), puis `call kernel_main` (on entre dans le C). Si le C
  revient : `cli` + `hlt` en boucle (on endort le CPU proprement).

> ### 🔎 Notion : le header Multiboot (MAGIC / FLAGS / CHECKSUM)
> C'est le **contrat** entre GRUB et notre kernel, 12 octets au tout début du binaire.
> - `MAGIC = 0x1BADB002` : signature imposée par la spec. GRUB la cherche dans les
>   **8192 premiers octets** du **fichier** (pas en RAM — c'est avant le chargement).
> - `FLAGS` : un **champ de bits** = nos demandes à GRUB. Bit 0 = aligner les modules
>   sur 4 Ko, bit 1 = fournir la carte mémoire.
> - `CHECKSUM = -(MAGIC + FLAGS)` : calculé pour que `MAGIC + FLAGS + CHECKSUM == 0`
>   **sur 32 bits**. GRUB additionne les 3 : si la somme « déborde » pile à 0, le header
>   est valide. (Sur 32 bits, l'addition « enroule » à zéro après 2³² : le checksum est
>   le complément qui complète la somme pour faire un tour complet.)
> - Le `linker.ld` garantit que ce header est **en tête** du binaire (`*(.multiboot)`
>   avant `*(.text)`), donc dans la fenêtre de recherche de GRUB.

### 2. `linker.ld` — où placer chaque morceau en mémoire

`ld` colle tous les `.o` et **assigne une adresse** à chaque section :
- `. = 1M` : le kernel est chargé à partir de **1 Mo** (le premier Mo est réservé au
  BIOS et à la mémoire vidéo, on se place au-dessus).
- `.multiboot` **en premier** dans `.text`, puis `.rodata`, `.data`, `.bss`, alignées
  sur 4 Ko. `ENTRY(_start)` désigne le point d'entrée.

### 3. L'interface écran VGA (`src/vga.c`)

En mode texte, l'écran = une grille **80×25**. Chaque case fait **2 octets** à l'adresse
`0xB8000` : 1 octet caractère + 1 octet couleur. Écrire à cette adresse = afficher.

> ### 🔎 Notion : la mémoire mappée (memory-mapped I/O)
> `0xB8000` n'est pas de la RAM ordinaire : cette adresse est **câblée à la carte vidéo**.
> La carte relit cette zone en continu et peint l'écran. Donc « afficher un caractère »
> = **écrire un mot de 16 bits** (`caractère | couleur << 8`) dans cette mémoire.

### 4. `src/kernel.c` — le point d'entrée C

`kernel_main` initialise le terminal puis affiche `42`. (Version mandatory pure gardée
en commentaire ; la version active intègre les bonus — voir plus bas.)

---

## BONUS

### 1. Scroll (`vga_scroll`)

Quand l'écran est plein, au lieu d'écraser le haut, **tout remonte d'une ligne** et la
dernière est vidée. Implémentation : on copie chaque ligne `i+1` sur la ligne `i`, puis
on remplit la dernière ligne d'espaces. Pas d'historique : une ligne sortie par le haut
est **perdue** (pas de « molette » pour remonter — ça, c'est une feature du terminal hôte,
pas du matériel).

### 2. Couleurs (`vga_setcolor`)

16 couleurs (`enum vga_color`). `vga_setcolor(fg, bg)` construit l'octet couleur et
l'applique à tout le texte écrit **ensuite**.

> ### 🔎 Notion : champ de bits (l'octet couleur)
> Un octet (8 bits) est coupé en deux moitiés de 4 bits : les **4 bits bas** = couleur du
> texte, les **4 bits hauts** = couleur du fond. D'où `color = fg | (bg << 4)` : `<< 4`
> pousse le fond dans la moitié haute. (Même principe que les FLAGS multiboot : on range
> plusieurs infos dans un seul nombre, chaque position de bit a un rôle défini.)

### 3. Curseur matériel (`vga_update_cursor`)

Le curseur clignotant se place à la position d'écriture (`row*80+column`). **Nouveauté
majeure** : on ne pilote plus l'écran par la mémoire, mais par des **ports I/O**.

> ### 🔎 Notion : les ports I/O (parler au matériel)
> Le x86 a **deux espaces d'adresses séparés** :
> - l'**espace mémoire** (RAM, `0xB8000`) → atteint avec `mov` / pointeurs ;
> - l'**espace I/O** (ports `0x3D4`, `0x3D5`, `0x60`…) → atteint **uniquement** avec les
>   instructions `in` / `out`.
>
> Ce n'est **pas l'adresse qui choisit le monde, c'est l'instruction**. Le curseur se
> règle via 2 ports : `0x3D4` (index : « quel registre interne ? ») puis `0x3D5` (data :
> « quelle valeur »). La position (0–1999) ne tient pas sur 8 bits → on l'envoie en deux
> octets (registres `0x0E` haut et `0x0F` bas).

> ### 🔎 Notion : écrire de l'ASM dans du C (asm inline)
> Pour exécuter l'instruction `out`, on l'insère dans une fonction C :
> ```c
> static inline void outb(uint16_t port, uint8_t val) {
>     __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
> }
> ```
> - `__asm__` : insère de l'assembleur brut. `volatile` : « ne supprime/déplace pas »
>   (effet de bord matériel, invisible pour gcc).
> - `%0`/`%1` = les opérandes dans l'ordre. `"a"(val)` : mets `val` dans le registre `al`
>   (l'instruction `out` l'exige). `"Nd"(port)` : mets `port` dans `dx` (ou en immédiat
>   si petite constante). `inb` est le miroir pour **lire** un port : il a une sortie
>   `"=a"(ret)` (le `=` = « ça me renvoie une valeur »).

### 4. Clavier (`src/keyboard.c`, polling)

Taper au clavier → les caractères s'affichent en direct (+ backspace). Méthode **polling**
(pas d'interruptions, réservées à un projet ultérieur).

> ### 🔎 Notion : scancode, ports clavier, polling
> Le clavier n'envoie **pas** une lettre, mais un **scancode** (numéro de la touche
> physique). On le traduit en caractère via une **table** (`keymap[scancode]`).
> - On lit le scancode sur le port **`0x60`** (données), mais seulement quand le bit 0 du
>   port **`0x64`** (statut) dit « une touche est prête ». « Polling » = on interroge ce
>   bit en boucle (`while (!(inb(0x64) & 1));`).
> - Chaque touche génère **deux** scancodes : appui (« make ») et relâchement (« break »
>   = make + 0x80). Pour un écho simple, on ignore les relâchements (scancode ≥ 128).
> - Le backspace (`'\b'`) est géré dans `vga_putchar` : reculer d'une case + écrire un
>   espace.

### 5. printk (`src/printk.c`, fonction `ft_printk`)

Affichage **formaté** : `%d %i %u %x %X %p %c %s %%`. C'est l'outil de debug n°1 pour la
suite (afficher une adresse en `%x`, une valeur en `%d`…). Porté depuis un `ft_printf`
de libft.

> ### 🔎 Notion : printf vs printk
> Même idée (texte formaté), contexte différent. `printf` tourne en userspace et écrit
> vers **stdout** via la libc/l'OS. `printk` tourne **dans le noyau** et écrit
> **directement** en mémoire vidéo, sans libc. Le portage = remplacer `write(1, …)` par
> `vga_putchar`.

> ### 🔎 Notion : `va_list` 32 bits vs 64 bits (le piège)
> Les arguments variables (`...`) se lisent avec `va_list`/`va_arg`. En **64 bits**,
> `va_list` est un tableau (le passer à une fonction propage l'avancement) ; en **32 bits**
> (notre cas), c'est un simple pointeur → le passer **par valeur** fait avancer une copie,
> et chaque `%` relirait le **même** argument. Solution : passer `va_list *` (par pointeur)
> aux helpers et faire `va_arg(*args, …)`.
>
> (Autre détail 32 bits : `%x`/`%u` passent par une conversion **non signée**
> `ft_digit_u`, sinon `(long)0xFFFFFFFF` deviendrait -1 et afficherait un `-`.)

### 6. Écrans multiples (`vga_screens_init`, `vga_switch`)

3 écrans virtuels, bascule avec **F1/F2/F3**, chacun garde son contenu et son curseur.

> ### 🔎 Notion : sauver / restaurer un état (context switch)
> L'écran **actif est `0xB8000` lui-même** ; on ne garde en RAM (tableau `screens[]`) que
> les écrans **inactifs**. Basculer = **sauvegarder** l'écran courant (0xB8000 → son
> tableau) + son curseur, puis **charger** la cible (son tableau → 0xB8000) + son curseur.
> C'est exactement le schéma d'un **context switch** (ce que fait un OS pour passer d'un
> programme à un autre : sauver l'état courant, charger un autre).
>
> Piège lié : les tableaux sont en `.bss`, donc **à zéro** au départ → un caractère 0 sur
> couleur 0 = **noir sur noir**. Il faut appeler `vga_screens_init()` pour les remplir
> d'espaces avec une vraie couleur, sinon les écrans inactifs sont invisibles.

---

## Notes

- Compile sans warning (`-Werror`), vérifié `multiboot : OK`.
- Flags : `-m32 -ffreestanding -fno-builtin -fno-stack-protector -fno-pie -nostdlib
  -nodefaultlibs -Wall -Wextra -Werror`.
- Les interruptions (IDT/PIC/IRQ) ne sont **pas** ici : elles relèvent d'un projet
  ultérieur (et doivent venir après la GDT).
