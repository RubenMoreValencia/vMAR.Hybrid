# Oráculos independientes H01

`reference/run_in_RStudio_HYBRID_H01.R` resuelve analíticamente el ejemplo de dos modos `dx/dt=1` hasta `x=1`, reinicia `x=0` y cambia a `dx/dt=-1`. La raíz esperada es `t=1` y el estado reiniciado `0`. El script no carga ni llama al código C.

El consumidor C instalado verifica por separado el contrato de enlace; CTest verifica la localización de evento y la transferencia de modo. Las salidas deben contrastarse en macOS; no se declara aceptación a partir de la existencia de estos scripts.
