/**
 * @file naive.c
 * @brief Version naïve (référence)
 */

#include <stddef.h>

/**
 * @brief Multiplication naïve C = A × B
 * @param A Matrice A
 * @param B Matrice B
 * @param res Matrice résultat
 * @param dim Dimension
 */
void naive_mul(float *A, float *B, float *res, size_t dim) {
  // Boucle sur les lignes de A
  for (size_t i = 0; i < dim; i++) {
    // Boucle sur les colonnes de B
    for (size_t j = 0; j < dim; j++) {
      float sum = 0.0f;
      // Produit scalaire ligne i de A par colonne j de B
      for (size_t k = 0; k < dim; k++) {
        sum += A[i * dim + k] * B[k * dim + j];  // Accès non contigu à B
      }
      res[i * dim + j] = sum;
    }
  }
}
