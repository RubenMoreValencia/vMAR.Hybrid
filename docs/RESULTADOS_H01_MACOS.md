# Resultados de aceptación local — H01

**Fecha:** 13 de diciembre de 2026.
**Equipo:** macOS 15.7.9; Apple Clang 17; CMake 3.21.2; R 4.6.0.

## Resultados observados

1. La fuente local de vMAR declara CMake 0.2.0, API 0.2, `vmar_step` y exporta `vmar::core`; no tiene metadatos Git.
2. vMAR Release compiló, pasó CTest 26/26 y se instaló en el prefijo de validación.
3. Hybrid Release configuró y compiló; la suite contractual ampliada pasó CTest 1/1.
4. Hybrid Debug ASan/UBSan configuró y compiló; la suite ampliada pasó CTest 1/1 sin reporte de sanitizer.
5. La instalación CMake de Hybrid y el consumidor C externo pasaron; salida `installed Hybrid consumer PASS`.
6. `nm -gU` mostró las cuatro funciones públicas: `vmar_hybrid_advance`, `vmar_hybrid_error_map`, `vmar_hybrid_status_string` y `vmar_hybrid_workspace_required`.
7. El oráculo R independiente pasó: evento en `t=1`, estado previo 1, posterior 0 y modo destino 2.
8. El manifiesto de la revisión ampliada de código y pruebas verificó 23/23 archivos en macOS. Esta actualización final solo cambia documentación y manifiesto; su verificación local queda pendiente.

La suite C ampliada incluye modos y reinicios; direcciones rising/falling/either; prioridad en empate; Euler/RK4; paso sin evento; estado bidimensional; límite de iteraciones; y atomicidad de salidas para errores de workspace, campo, guarda, reinicio y localización.

## Límites

El resultado es aceptación local del hito Hybrid H01 en esta máquina y revisión. `vMAR` no tiene commit local verificable y `vMAR.Hybrid` sigue marcado `0.1.0`, no publicado. Esta aprobación de H01 no declara terminada toda la MP-F7 ni crea release/tag.
