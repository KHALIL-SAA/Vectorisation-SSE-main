/**
 * @file scalar_reorg.c
 * @brief Version réorganisée (k-i-j)
 */

#include <stddef.h>

/**
 * @brief Multiplication avec boucles réorganisées
 * @param A Matrice A
 * @param B Matrice B
 * @param res Matrice résultat
 * @param dim Dimension
 */
void scalar_reorg_mul(float *A, float *B, float *res, size_t dim) {
  // Initialisation à zéro
  for (size_t i = 0; i < dim * dim; i++) {
    res[i] = 0.0f;
  }
  
  // Boucles réorganisées : k-i-j au lieu de i-j-k
  for (size_t k = 0; k < dim; k++) {           // K en premier
    for (size_t i = 0; i < dim; i++) {         // I en second
      float a_ik = A[i * dim + k];             // Charge une fois A[i,k]
      for (size_t j = 0; j < dim; j++) {       // J en dernier
        res[i * dim + j] += a_ik * B[k * dim + j];  // Accès séquentiel à B
      }
    }
  }
}
