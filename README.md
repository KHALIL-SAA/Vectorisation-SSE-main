# Vectorisation-SSE

Projet C de benchmark de multiplication de matrices: version naive, version scalaire optimisee et versions SSE vectorisees.

## Objectif

Mesurer l'impact des optimisations CPU sur une operation numerique lourde:

- reorganisation des boucles
- vectorisation SSE
- blocage cache (tiling)

## Arborescence

```text
TP2/
	src/
		matmul.c         # pilote benchmark
		naive.c          # version de reference
		scalar_reorg.c   # optimisation scalaire
		sse_vectoriel.c  # SSE vectoriel
		sse_block.c      # SSE + blocage cache
	README.md
RAPPORT_TP_SSE.pdf
```

## Prerequis

- CPU x86/x86_64 supportant SSE
- GCC ou Clang
- Environnement Linux/WSL ou MinGW

## Compilation

Compilation manuelle:

```bash
gcc -O2 -msse -msse2 -msse3 -o matmul.exe src/naive.c src/scalar_reorg.c src/sse_vectoriel.c src/sse_block.c src/matmul.c
```

Depuis `TP2/`.

## Execution

```bash
./matmul.exe
```

Le programme:

1. genere des matrices aleatoires.
2. calcule une reference naive.
3. execute les variantes optimisees.
4. compare la validite numerique.
5. affiche temps et speedups.

## Variantes comparees

1. `naive.c`: boucles i-j-k.
2. `scalar_reorg.c`: ordre de boucles optimise.
3. `sse_vectoriel.c`: intrinsics SSE sur vecteurs float.
4. `sse_block.c`: approche par blocs + SSE.

## Parametres experimentaux

Dans `TP2/src/matmul.c`:

- `DIM` (taille matrice, ex. 2048)
- `BLOCK_SIZE` (taille bloc cache, ex. 64)

## Conseils benchmark

- Fermer les applications en arriere-plan.
- Lancer plusieurs iterations et moyenner.
- Comparer uniquement sur la meme machine.
- Verifier que la frequence CPU n'est pas bridee.

## Resultats attendus

- Scalar reorg plus rapide que naive.
- SSE nettement plus rapide que scalar.
- SSE + blocking souvent la meilleure option sur grandes matrices.

## Livrables

- Code source C
- Rapport `RAPPORT_TP_SSE.pdf`
