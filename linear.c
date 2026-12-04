#include <stdio.h>
#include <string.h>
#include <math.h>

#include <likwid.h>

#include "utils.h"
#include "linear.h"

#define UJ 4   // fator de unroll & jam (o corpo abaixo esta escrito para 4)

void eliminacaoGauss(double **A, double *b, int n) {
  for (int i = 0; i < n; ++i) {
    int iMax = i;   	  
    for (int k = i+1; k < n; ++k) {
      if (fabs(A[k][i]) > fabs(A[iMax][i]))
	iMax = k;
    }

    if (iMax != i) {
      double *tmp, aux;
      tmp = A[i];
      A[i] = A[iMax];
      A[iMax] = tmp;

      aux = b[i];
      b[i] = b[iMax];
      b[iMax] = aux;
    }

    // Unroll & jam do laco k (fator UJ): as UJ linhas k..k+UJ-1 sao
    // atualizadas no MESMO laco j, entao A[i][j] e' carregado uma vez
    // so' para UJ linhas.
    int k = i+1;
    for (; k + UJ <= n; k += UJ) {
      double piv = A[i][i];
      double m0 = A[k][i]   / piv;
      double m1 = A[k+1][i] / piv;
      double m2 = A[k+2][i] / piv;
      double m3 = A[k+3][i] / piv;
      A[k][i] = A[k+1][i] = A[k+2][i] = A[k+3][i] = 0.0;

      double *Ai = A[i], *A0 = A[k], *A1 = A[k+1], *A2 = A[k+2], *A3 = A[k+3];
      for (int j = i+1; j < n; ++j) {
        double aij = Ai[j];
        A0[j] -= aij*m0;
        A1[j] -= aij*m1;
        A2[j] -= aij*m2;
        A3[j] -= aij*m3;
      }
      b[k]   -= b[i]*m0;
      b[k+1] -= b[i]*m1;
      b[k+2] -= b[i]*m2;
      b[k+3] -= b[i]*m3;
    }
    // residuo: linhas que sobraram (n-i-1 nao multiplo de UJ)
    for (; k < n; ++k) {
      double m = A[k][i] / A[i][i];
      A[k][i]  = 0.0;
      for (int j = i+1; j < n; ++j)
        A[k][j] -= A[i][j]*m;
      b[k] -= b[i]*m;
    }
  }
}

void retrossubs(double **A, double *b, double *x, int n) {
  for (int i = n-1; i >= 0; --i) {
    x[i] = b[i];
    for (int j = i+1; j < n; ++j)
      x[i] -= A[i][j]*x[j];
    x[i] /= A[i][i];
  }
}

void resolveSL(double **A, double *b, double *x, int n) {
  string_t marca = markerName("GAUSS", n);   // marcador LIKWID: GAUSS_<n>

  rtime_t tTotal = timestamp();

  rtime_t tGauss = timestamp();
  LIKWID_MARKER_START(marca);
  eliminacaoGauss(A, b, n);
  LIKWID_MARKER_STOP(marca);
  tGauss = timestamp() - tGauss;

  retrossubs(A, b, x, n);

  tTotal = timestamp() - tTotal;
  printf("TEMPO_GAUSS: %.6f ms (n=%d)\n", tGauss, n);
  printf("TEMPO_TOTAL: %.6f ms (n=%d)\n", tTotal, n);

  free(marca);
}
