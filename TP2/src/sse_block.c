/**
 * @file sse_block.c
 * @brief Version par blocs + SSE (BONUS)
 */

#include <stddef.h>
#include <xmmintrin.h>

#define BLOCK_SIZE 64  // Taille des blocs 64×64

/**
 * @brief Multiplication par blocs avec SSE
 * @param A Matrice A
 * @param B Matrice B
 * @param res Matrice résultat
 * @param dim Dimension
 */
void sse_block_mul(float *A, float *B, float *res, size_t dim) {
  // Initialisation à zéro
  for (size_t i = 0; i < dim * dim; i++) {
    res[i] = 0.0f;
  }
  
  // Boucles externes : découpage en blocs 64×64
  for (size_t kk = 0; kk < dim; kk += BLOCK_SIZE) {      // Blocs en k
    for (size_t ii = 0; ii < dim; ii += BLOCK_SIZE) {    // Blocs en i
      for (size_t jj = 0; jj < dim; jj += BLOCK_SIZE) {  // Blocs en j
        
        // Boucles internes : multiplication d'un bloc 64×64
        for (size_t k = kk; k < kk + BLOCK_SIZE && k < dim; k++) {
          for (size_t i = ii; i < ii + BLOCK_SIZE && i < dim; i++) {
            // Broadcast A[i,k] dans registre SSE
            __m128 a_ik = _mm_set1_ps(A[i * dim + k]);
            
            // Boucle vectorisée sur j (4 floats à la fois)
            for (size_t j = jj; j < jj + BLOCK_SIZE && j < dim; j += 4) {
              __m128 b = _mm_load_ps(&B[k * dim + j]);    // Charge B[k,j:j+3]
              __m128 c = _mm_load_ps(&res[i * dim + j]);  // Charge C[i,j:j+3]
              c = _mm_add_ps(c, _mm_mul_ps(a_ik, b));     // C += A[i,k] * B
              _mm_store_ps(&res[i * dim + j], c);         // Sauvegarde
            }
          }
        }
      }
    }
  }
}
