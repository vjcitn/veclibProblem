/* clang -O2 -DACCELERATE_NEW_LAPACK prob.c -framework Accelerate -o sigc */
/* then */
/* ./sigc on */
/* will report errors */
/* without argument "on" there should be no errors */
/* problem was noted at https://stat.ethz.ch/pipermail/r-sig-mac/2026-October/015402.html */
/* this code from claude */
#include <Accelerate/Accelerate.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
static volatile sig_atomic_t hits = 0;
static void h(int s) { hits++; }

int main(int c, char **v) {
    int n = 3752, p = 306, bad = 0, runs = 0; size_t L = (size_t)n*p; double *x = malloc(n*8), *y = malloc(p*8), *a =
  malloc(L*8), *z = malloc(L*8);
    srand(1); for (int i = 0; i < n; i++) x[i] = rand()/(double)RAND_MAX; for (int i = 0; i < p; i++) y[i] =
  rand()/(double)RAND_MAX;
    #define F(o) cblas_dgemm(CblasColMajor, CblasNoTrans, CblasTrans, n, p, 1, 1.0, x, n, y, p, 0.0, o, n)
    F(a); if (c > 1) { signal(SIGALRM, h); struct itimerval t = {{0, 1000}, {0, 1000}}; setitimer(ITIMER_REAL, &t,
  NULL); }
    time_t t0 = time(NULL); while (time(NULL) - t0 < 5) { F(z); runs++; bad += memcmp(a, z, L*8) != 0; }
    printf("C, no R: signals handled %d, wrong products %d of %d\n", (int)hits, bad, runs); return 0; 
}
