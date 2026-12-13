# Oraculo analitico independiente del codigo C para el evento x=1.
run_hybrid_h01_oracle <- function() {
  t0 <- 0; x0 <- 0; velocidad <- 1; umbral <- 1
  evento <- (umbral - x0) / velocidad
  x_pre <- x0 + velocidad * evento
  x_post <- 0
  modo_post <- 2L
  stopifnot(abs(evento - 1) < 1e-14, abs(x_pre - 1) < 1e-14, x_post == 0, modo_post == 2L)
  cat("HYBRID-H01 independent R oracle\n")
  cat(sprintf("event_time=%.12g, pre_state=%.12g, post_state=%.12g, mode=%d\n", evento, x_pre, x_post, modo_post))
  cat("HYBRID-H01 independent R oracle PASS\n")
  invisible(list(event_time=evento, pre_state=x_pre, post_state=x_post, mode=modo_post))
}
run_hybrid_h01_oracle()
