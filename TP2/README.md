# TP SIMD - Multiplication de Matrices

Ce projet implémente différentes versions optimisées de la multiplication de matrices en C, en utilisant les instructions SIMD (SSE).

## Structure du projet

```
TP2/
├── src/
│   ├── naive.c          - Version naïve (référence i-j-k)
│   ├── scalar_reorg.c   - Version avec réorganisation des boucles (k-i-j)
│   ├── sse_vectoriel.c  - Version vectorisée avec SSE (block sizes 4/8/16)
│   ├── sse_block.c      - Version par blocs 64x64 avec SSE
│   └── matmul.c         - Programme principal
├── Makefile
└── README.md
```

## Compilation

```bash
make
```

Le Makefile compile tous les fichiers sources et crée l'exécutable `matmul.exe`.

## Exécution

```bash
./matmul.exe
```

Le programme teste les 5 implémentations sur des matrices 2048×2048 et affiche :
- Le temps d'exécution de chaque version
- Le speedup par rapport à la version naïve
- La vérification de la validité des résultats

## Les 5 implémentations

### 1. Version naïve (naive.c)
- Ordre des boucles : i-j-k
- Accès par colonnes à la matrice B (mauvaise localité cache)
- Sert de référence pour calculer les speedups

### 2. Version réorganisée (scalar_reorg.c)
- Ordre des boucles : k-i-j
- Accès séquentiel à B (meilleure localité cache)
- Speedup attendu : 2-3x

### 3. Version SSE vectorielle (sse_vectoriel.c)
- Utilise les intrinsics SSE (_mm_load_ps, _mm_mul_ps, _mm_add_ps)
- Traite 4 floats en parallèle
- 3 variantes avec block size : 4, 8 ou 16
- Speedup attendu : 5-15x

### 4. Version par blocs (sse_block.c)
- Découpe les matrices en blocs 64×64 pour optimiser l'utilisation du cache
- Combine tiling + vectorisation SSE
- Speedup attendu : 15-30x

## Compilation manuelle

```bash
gcc -O2 -msse -msse2 -msse3 -o matmul.exe src/naive.c src/scalar_reorg.c src/sse_vectoriel.c src/sse_block.c src/matmul.c
```

## Nettoyage

```bash
make clean
```

## Configuration

Dans [src/matmul.c](src/matmul.c) :
- `#define DIM 2048` - Dimension des matrices (défaut: 2048)
- `#define BLOCK_SIZE 64` - Taille des blocs pour la version par blocs
