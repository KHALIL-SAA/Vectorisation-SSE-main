/**
 * @file sse_vectoriel.c
 * @brief Version vectorisée SSE
 */

#include <stddef.h>
#include <xmmintrin.h>  // SSE intrinsics

/**
 * @brief Multiplication vectorisée avec SSE (4/8/16)
 * @param A Matrice A
 * @param B Matrice B
 * @param res Matrice résultat
 * @param dim Dimension (multiple de block_size)
 * @param block_size Taille bloc (4, 8 ou 16)
 */
void sse_mul(float *A, float *B, float *res, size_t dim, int block_size) {
  // Initialisation à zéro
  for (size_t i = 0; i < dim * dim; i++) {
    res[i] = 0.0f;
  }
  
  // Boucles k-i-j comme version réorganisée
  for (size_t k = 0; k < dim; k++) {
    for (size_t i = 0; i < dim; i++) {
      // Broadcast A[i,k] dans un registre SSE (4 copies)
      __m128 a_ik = _mm_set1_ps(A[i * dim + k]);
      
      // Boucle vectorisée : traite 4/8/16 éléments à la fois
      for (size_t j = 0; j < dim; j += block_size) {
        // Premier groupe de 4 floats
        if (block_size >= 4) {
          __m128 b1 = _mm_load_ps(&B[k * dim + j]);        // Charge B[k,j:j+3]
          __m128 c1 = _mm_load_ps(&res[i * dim + j]);      // Charge C[i,j:j+3]
          c1 = _mm_add_ps(c1, _mm_mul_ps(a_ik, b1));       // C += A[i,k] * B[k,j:j+3]
          _mm_store_ps(&res[i * dim + j], c1);             // Sauvegarde
        }
        
        // Deuxième groupe de 4 floats (pour block_size=8 ou 16)
        if (block_size >= 8) {
          __m128 b2 = _mm_load_ps(&B[k * dim + j + 4]);    // B[k,j+4:j+7]
          __m128 c2 = _mm_load_ps(&res[i * dim + j + 4]);  // C[i,j+4:j+7]
          c2 = _mm_add_ps(c2, _mm_mul_ps(a_ik, b2));
          _mm_store_ps(&res[i * dim + j + 4], c2);
        }
        
        // Troisième et quatrième groupes (pour block_size=16)
        if (block_size >= 16) {
          __m128 b3 = _mm_load_ps(&B[k * dim + j + 8]);    // B[k,j+8:j+11]
          __m128 c3 = _mm_load_ps(&res[i * dim + j + 8]);
          c3 = _mm_add_ps(c3, _mm_mul_ps(a_ik, b3));
          _mm_store_ps(&res[i * dim + j + 8], c3);
          
          __m128 b4 = _mm_load_ps(&B[k * dim + j + 12]);   // B[k,j+12:j+15]
          __m128 c4 = _mm_load_ps(&res[i * dim + j + 12]);
          c4 = _mm_add_ps(c4, _mm_mul_ps(a_ik, b4));
          _mm_store_ps(&res[i * dim + j + 12], c4);
        }
      }
    }
  }
}
