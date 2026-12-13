# vMAR.Hybrid

**vMAR.Hybrid** es el componente del ecosistema vMAR para describir sistemas dinámicos por modos y ejecutar transiciones disparadas por eventos. Pertenece a **MP-F7 / SPEC-10** del Plan Maestro.

Este candidato compone el integrador continuo de `vMAR` mediante su API `vmar_step`. Hybrid decide qué campo corresponde al modo activo, detecta cruces de guardas, localiza el instante del evento y aplica el reinicio definido por el usuario.

## Alcance H01

H01 propone un paso explícito en el modo activo. Si una guarda cruza cero, Hybrid localiza el primer evento detectable, aplica su reinicio y devuelve el nuevo estado y modo. Si no hay evento, devuelve el estado al final del paso. El consumidor controla los pasos posteriores y el horizonte total. El contrato incluye dimensión configurable, direcciones de guarda, prioridades y errores con salidas protegidas.

## Límites

Hybrid no implementa otro integrador. H01 no resuelve DAE, contacto, fricción, impulsos, complementariedad, planificación ni optimización. Bisección detecta cruces observados en los extremos del paso y no garantiza descubrir múltiples cruces dentro de un único paso ni diagnostica estabilidad global.

## Dependencia y estado

Se requiere `vMAR` 0.2.0 con `include/vmar/vmar.h`, `vmar_step` y el target CMake `vmar::core`. H01 pasó aceptación local macOS: vMAR CTest 26/26; Hybrid Release y ASan/UBSan 1/1 cada uno; consumidor instalado, símbolos públicos, oráculo R y SHA-256 PASS. La fuente local de vMAR no tiene metadatos Git.

`0.1.0` permanece como candidato no publicado. La aceptación local de H01 no declara completa toda la MP-F7 ni implica release. Consulte [estado y alcance](docs/ESTADO_ACEPTACION.md) y [resultados H01](docs/RESULTADOS_H01_MACOS.md).

## Uso

La API C está en `include/vmar_hybrid/hybrid.h`; el ejemplo de consumidor instalado está en `examples/installed_consumer`. La referencia independiente en R se ejecuta desde RStudio con `source("reference/run_in_RStudio_HYBRID_H01.R", encoding = "UTF-8")`; no carga ni invoca la biblioteca C.
