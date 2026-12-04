#include <stdio.h>
#include <math.h>

#include <likwid.h>

#include "utils.h"
#include "linear.h"

int main ()
{
  double **A, *x, *b; // sistema linear Ax = b de tamanho n
  int n, i = 1;

  LIKWID_MARKER_INIT;

  while (scanf("%d", &n) != EOF) {
  
    // aloca e lê sistema linear
    double erro;
    scanf("%lf", &erro); // nao usado
    
    A = (double **) malloc(sizeof(double *) * n);
    for (int i = 0; i < n; ++i)
      A[i] = (double *) malloc(sizeof(double) * n);
    b = (double *) malloc(sizeof(double) * n);
    x = (double *) malloc(sizeof(double) * n);
        
    for(int i = 0; i < n; ++i)
      for(int j = 0; j < n; ++j)
	scanf ("%lg", &(A[i][j]));
    for(int i=0; i < n; ++i)
      scanf ("%lg", &(b[i]));
  
    // resolve SL
    resolveSL(A, b, x, n);
    
    // imprime solucao
    printf("\n***** Sistema %d --> n = %d\n", i++, n);
    printf("  --> X: ");
    for (int j = 0; j < n; ++j)
      printf("%.7g ", x[j]);
    printf("\n");
  
    // libera SL
    free(x); 
    free(b);
    for (int j = 0; j < n; ++j)
      free(A[j]);
    free(A);
  }
  
  LIKWID_MARKER_CLOSE;

  return 0;  
}

