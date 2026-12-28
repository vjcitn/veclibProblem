# veclibProblem
provides code showing interaction between mclapply and macos signal handling.  Claude's account:

## What the C code does'

It computes a rank-1 product z = x yᵀ (3752 × 306) once as a reference. It then recomputes it for 5 seconds and compares each result byte for byte.
With any command-line argument, a 1 ms SIGALRM timer runs. Its handler only increments a counter, so it can't legitimately affect z.

The exact comparison is fair here. With an inner dimension of 1, each cell is a single multiplication. There is no summation order for threading to change, so any mismatch is a real error.

Run it both ways. Zero wrong without an argument and some wrong with one points to signals as the cause.

## Likely mechanism

On M4 and later, Accelerate uses Arm's matrix extension (SME). It runs in "streaming mode" with 512-bit vector registers.

The R-SIG-Mac author, reading Apple's kernel source, concluded that the kernel enters the handler without leaving streaming mode, then keeps only 128 bits of each vector register on return. mail-archive.com

The product resumes with three quarters of each register lost. That fits his finding that some wrong cells were exactly zero. mail-archive.com

## R code
```
> source("prob.R", echo=TRUE)

>   library(parallel)
1/0 packages newly attached/loaded, see sessionInfo() for details.

>   set.seed(1); x <- runif(3752); y <- runif(306) # big enough to use Arm matrix extension "SME"

>   ref <- x %*% t(y)

>   bad <- 0

>   for (r in 1:200) {
+     mclapply(1:6, identity, mc.cores = 6)      # the children do nothing
+     bad <- bad + !identical(x %*% t(y), ref)   # c .... [TRUNCATED] 

>   bad   # 155 of 200 here; 0 without the mclapply line
[1] 158
```

Note that bad is 0 when
```
> sessionInfo()$BLAS
[1] "/Library/Frameworks/R.framework/Versions/4.6/Resources/lib/libRblas.0.dylib"
```
