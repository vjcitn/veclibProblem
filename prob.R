  library(parallel)
  set.seed(1); x <- runif(3752); y <- runif(306)
  ref <- x %*% t(y)
  bad <- 0
  for (r in 1:200) {
    mclapply(1:6, identity, mc.cores = 6)      # the children do nothing
    bad <- bad + !identical(x %*% t(y), ref)   # computed in the parent
  }
  bad   # 155 of 200 here; 0 without the mclapply line
