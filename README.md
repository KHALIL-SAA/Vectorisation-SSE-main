# Vectorisation-SSE

Projet C de comparaison de plusieurs implementations de multiplication de matrices, de la version naive a des versions SSE vectorisees.

## 1. Structure

Le code est dans `Saadate_Sedkaoui_TpSSE/TP2/src/`:

- `matmul.c`: programme principal de benchmark
- `naive.c`: version de reference
- `scalar_reorg.c`: reorganisation des boucles
- `sse_vectoriel.c`: version SSE (plusieurs tailles de blocs)
- `sse_block.c`: version bloc + SSE

## 2. Objectif

Comparer:

- temps d'execution,
- validite numerique,
- speedup de chaque version versus la version naive.

## 3. Prerequis

- GCC/Clang avec support SSE
- Systeme x86/x86_64

## 4. Compilation (sans Makefile)

Depuis `Saadate_Sedkaoui_TpSSE/TP2`:

```bash
gcc -O2 -msse -msse2 -msse3 -o matmul.exe src/naive.c src/scalar_reorg.c src/sse_vectoriel.c src/sse_block.c src/matmul.c
```

## 5. Execution

```bash
./matmul.exe
```

Le programme:

1. genere des matrices aleatoires,
2. calcule une reference naive,
3. execute les versions optimisees,
4. verifie les erreurs et affiche les speedups.

## 6. Parametres techniques

Dans `src/matmul.c`:

- `DIM` (dimension, par defaut 2048)
- `BLOCK_SIZE` (taille de bloc, par defaut 64)

## 7. Notes de benchmark

- Fermer les processus lourds pendant les mesures.
- Faire plusieurs runs et moyenner.
- Comparer sur la meme machine pour des resultats coherents.
