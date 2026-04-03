/**
 * @file matmul.c
 * @brief Programme principal - test des 6 versions
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/** @brief Dimension par défaut des matrices (2048×2048) */
#define DIM 2048

/** @brief Taille des blocs pour la version cache blocking */
#define BLOCK_SIZE 64

// Déclarations des 4 fonctions (implémentées dans des fichiers séparés)
void naive_mul(float *A, float *B, float *res, size_t dim);
void scalar_reorg_mul(float *A, float *B, float *res, size_t dim);
void sse_mul(float *A, float *B, float *res, size_t dim, int block_size);
void sse_block_mul(float *A, float *B, float *res, size_t dim);

/**
 * @brief Vérifie la validité du résultat
 * @param res Résultat à vérifier
 * @param ref Référence
 * @param dim Dimension
 * @return 1 si correct, 0 sinon
 */
int check(float *res, float *ref, size_t dim) {
  int errors = 0;
  for (size_t i = 0; i < dim * dim; i++) {
    float diff = ref[i] - res[i];
    if (diff > 0.01f || diff < -0.01f) {
      if (errors < 10) {
        printf("   Erreur a l'indice %zu: attendu=%f, obtenu=%f, diff=%f\n", 
               i, ref[i], res[i], diff);
      }
      errors++;
    }
  }
  
  if (errors == 0) {
    printf("   >> Verification reussie!\n");
    return 1;
  } else {
    printf("   >> %d erreurs detectees\n", errors);
    return 0;
  }
}

/**
 * @brief Mesure le temps d'exécution
 * @param func Fonction à tester
 * @param A Matrice A
 * @param B Matrice B
 * @param C Matrice résultat
 * @param dim Dimension
 * @param nom Nom de la version
 * @return Temps en secondes
 */
double mesure_temps(void (*func)(float*, float*, float*, size_t), 
                    float *A, float *B, float *C, size_t dim, const char *nom) {
  clock_t debut = clock();
  func(A, B, C, dim);
  clock_t fin = clock();
  
  double temps = ((double)(fin - debut)) / CLOCKS_PER_SEC;
  printf("%s: %.4f secondes\n", nom, temps);
  
  return temps;
}

/**
 * @brief Programme principal - test 2048×2048
 * @return 0 si succès
 */
int main() {
  size_t dim = DIM;
  
  printf("=== TP SIMD - Multiplication de matrices %zux%zu ===\n\n", dim, dim);
  
  // Allocation mémoire
  float *A = malloc(dim * dim * sizeof(float));
  float *B = malloc(dim * dim * sizeof(float));
  float *C = malloc(dim * dim * sizeof(float));
  float *ref = malloc(dim * dim * sizeof(float));
  
  if (A == NULL || B == NULL || C == NULL || ref == NULL) {
    printf("Erreur d'allocation mémoire\n");
    return 1;
  }
  
  // Initialisation avec des valeurs aléatoires
  srand(42);
  for (size_t i = 0; i < dim * dim; i++) {
    A[i] = (float)(rand() % 10);
    B[i] = (float)(rand() % 10);
  }
  
  // Calcul de référence avec la version naive
  printf("Calcul de la matrice de référence...\n");
  naive_mul(A, B, ref, dim);
  
  printf("\n=== Tests des différentes implémentations ===\n\n");
  
  // Test version naive
  double t_naive = mesure_temps(naive_mul, A, B, C, dim, "1. Version naive");
  
  // Test version réorganisée
  double t_reorg = mesure_temps(scalar_reorg_mul, A, B, C, dim, "2. Version reorganisee");
  if (check(C, ref, dim)) {
    printf("   Speedup: %.2fx\n", t_naive / t_reorg);
  }
  
  // Test version SSE-4
  printf("3. Version SSE (block=4): ");
  fflush(stdout);
  clock_t debut = clock();
  sse_mul(A, B, C, dim, 4);
  clock_t fin = clock();
  double t_sse4 = ((double)(fin - debut)) / CLOCKS_PER_SEC;
  printf("%.4f secondes\n", t_sse4);
  if (check(C, ref, dim)) {
    printf("   Speedup: %.2fx\n", t_naive / t_sse4);
  }
  
  // Test version SSE-8
  printf("4. Version SSE (block=8): ");
  fflush(stdout);
  debut = clock();
  sse_mul(A, B, C, dim, 8);
  fin = clock();
  double t_sse8 = ((double)(fin - debut)) / CLOCKS_PER_SEC;
  printf("%.4f secondes\n", t_sse8);
  if (check(C, ref, dim)) {
    printf("   Speedup: %.2fx\n", t_naive / t_sse8);
  }
  
  // Test version SSE-16
  printf("5. Version SSE (block=16): ");
  fflush(stdout);
  debut = clock();
  sse_mul(A, B, C, dim, 16);
  fin = clock();
  double t_sse16 = ((double)(fin - debut)) / CLOCKS_PER_SEC;
  printf("%.4f secondes\n", t_sse16);
  if (check(C, ref, dim)) {
    printf("   Speedup: %.2fx\n", t_naive / t_sse16);
  }
  
  // Test version par blocs avec SSE
  double t_block = mesure_temps(sse_block_mul, A, B, C, dim, "6. Version par blocs + SSE");
  if (check(C, ref, dim)) {
    printf("   Speedup: %.2fx\n", t_naive / t_block);
  }
  
  printf("\n=== Résumé des performances ===\n");
  printf("Meilleur speedup obtenu: %.2fx\n", t_naive / t_block);
  
  // Libération mémoire
  free(A);
  free(B);
  free(C);
  free(ref);
  
  return 0;
}



// ============================================================================
// VERSION ALTERNATIVE : BENCHMARK MULTI-DIMENSIONS
// ============================================================================
// Cette version teste plusieurs dimensions pour analyser le comportement
// des optimisations selon la taille des matrices.

/*

int main() {
  // Dimensions à tester (7 valeurs de 250 à 3072)
  size_t dimensions[] = {256, 512, 1024, 1536, 2048, 2560, 3072};
  int nb_dims = 7;
  
  printf("=== BENCHMARK MULTI-DIMENSIONS - Multiplication de matrices ===\n");
  printf("Test de %d dimensions : ", nb_dims);
  for (int d = 0; d < nb_dims; d++) {
    printf("%zu ", dimensions[d]);
  }
  printf("\n\n");
  
  // Boucle sur toutes les dimensions
  for (int d = 0; d < nb_dims; d++) {
    size_t dim = dimensions[d];
    
    printf("\n[%d/%d] ========== Dimension %zux%zu ==========\n", d+1, nb_dims, dim, dim);
    
    // Allocation mémoire
    float *A = malloc(dim * dim * sizeof(float));
    float *B = malloc(dim * dim * sizeof(float));
    float *C = malloc(dim * dim * sizeof(float));
    
    if (A == NULL || B == NULL || C == NULL) {
      printf("Erreur d'allocation mémoire pour dim=%zu\n", dim);
      continue;
    }
    
    // Initialisation avec des valeurs aléatoires
    srand(42);
    for (size_t i = 0; i < dim * dim; i++) {
      A[i] = (float)(rand() % 5);
      B[i] = (float)(rand() % 5);
    }
    
    double t_naive, t_reorg, t_sse4, t_sse8, t_sse16, t_block;
    clock_t debut, fin;
    
    // VERSION NAIVE
    printf("  1. Naive....... ");
    fflush(stdout);
    debut = clock();
    naive_mul(A, B, C, dim);
    fin = clock();
    t_naive = ((double)(fin - debut)) / CLOCKS_PER_SEC;
    printf("%.3fs\n", t_naive);
    
    // VERSION REORGANISEE
    printf("  2. Reorg....... ");
    fflush(stdout);
    debut = clock();
    scalar_reorg_mul(A, B, C, dim);
    fin = clock();
    t_reorg = ((double)(fin - debut)) / CLOCKS_PER_SEC;
    printf("%.3fs (speedup: %.2fx)\n", t_reorg, t_naive/t_reorg);
    
    // VERSION SSE-4
    printf("  3. SSE-4....... ");
    fflush(stdout);
    debut = clock();
    sse_mul(A, B, C, dim, 4);
    fin = clock();
    t_sse4 = ((double)(fin - debut)) / CLOCKS_PER_SEC;
    printf("%.3fs (speedup: %.2fx)\n", t_sse4, t_naive/t_sse4);
    
    // VERSION SSE-8
    printf("  4. SSE-8....... ");
    fflush(stdout);
    debut = clock();
    sse_mul(A, B, C, dim, 8);
    fin = clock();
    t_sse8 = ((double)(fin - debut)) / CLOCKS_PER_SEC;
    printf("%.3fs (speedup: %.2fx)\n", t_sse8, t_naive/t_sse8);
    
    // VERSION SSE-16
    printf("  5. SSE-16...... ");
    fflush(stdout);
    debut = clock();
    sse_mul(A, B, C, dim, 16);
    fin = clock();
    t_sse16 = ((double)(fin - debut)) / CLOCKS_PER_SEC;
    printf("%.3fs (speedup: %.2fx)\n", t_sse16, t_naive/t_sse16);
    
    // VERSION PAR BLOCS
    printf("  6. Block....... ");
    fflush(stdout);
    debut = clock();
    sse_block_mul(A, B, C, dim);
    fin = clock();
    t_block = ((double)(fin - debut)) / CLOCKS_PER_SEC;
    printf("%.3fs (speedup: %.2fx)\n", t_block, t_naive/t_block);
    
    printf("\n  >> Meilleur speedup: %.2fx (version par blocs)\n", t_naive/t_block);
    
    // Libération mémoire
    free(A);
    free(B);
    free(C);
  }
  
  printf("\n=== BENCHMARK TERMINE ===\n");
  
  return 0;
}*/
