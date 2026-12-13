# Estado de aceptación — MP-F7 / H01

**Candidato:** `0.1.0` — no publicado.
**Validación local:** 13-12-2026.
**Entorno:** macOS 15.7.9, Apple Clang 17, CMake 3.21.2 y R 4.6.0.

## Puertas ejecutadas

| Puerta | Resultado observado | Evidencia local |
|---|---|---|
| Fuente local vMAR 0.2.0; API 0.2; `vmar_step`; target `vmar::core` | PASS | Fuente sin metadatos Git; header y export CMake verificados. |
| vMAR Release: configuración y compilación | PASS | `Validacion_vMAR_Hybrid_H01/vmar-build-release.log` |
| vMAR CTest | PASS, 26/26 | `.../vmar-ctest-release.log` |
| Instalación de vMAR | PASS | `.../vmar-install.log`; biblioteca, header y paquete CMake instalados. |
| Hybrid Release: configuración y compilación | PASS | `.../hybrid-configure-release.log`, `.../hybrid-build-release.log` |
| Hybrid CTest ampliado Release | PASS, 1/1 | `.../hybrid-build-release-expanded.log`, `.../hybrid-ctest-release-expanded.log` |
| Hybrid ASan/UBSan: configuración y compilación | PASS | `.../hybrid-configure-sanitize.log`, `.../hybrid-build-sanitize-expanded.log` |
| Hybrid CTest ampliado ASan/UBSan | PASS, 1/1 | `.../hybrid-ctest-sanitize-expanded.log` |
| Instalación y consumidor CMake externo | PASS | `.../hybrid-install.log`, `.../consumer-run.log`; salida `installed Hybrid consumer PASS`. |
| Símbolos públicos | PASS | `nm -gU`: `advance`, `error_map`, `status_string`, `workspace_required`. |
| Oráculo R independiente | PASS | Salida: `HYBRID-H01 independent R oracle PASS`; evento 1, preestado 1, reinicio 0, modo 2. |
| SHA-256 de revisión ampliada de código y pruebas | PASS | 23/23 archivos verificados en la extracción de `H01_suite_ampliada`; la verificación local de esta última actualización documental queda pendiente. |

## Cobertura H01 ejecutada

La suite contractual ampliada verifica: modo activo y transición; delegación de pasos a vMAR; guardas ascendentes, descendentes y bidireccionales; localización por bisección y límite de iteraciones; desempate de eventos por prioridad; Euler y RK4; paso sin evento; estado de dos dimensiones; y preservación de las salidas ante errores de workspace, campo, guarda, reinicio y localización.

El consumidor externo verifica la configuración CMake instalada y el enlace transitivo con vMAR. El oráculo R confirma de forma independiente el caso analítico base. No hay binding Python en este candidato.

## Alcance de la aceptación

Estas evidencias respaldan la aceptación local del hito **Hybrid H01** en el entorno indicado. No acreditan commit o publicación de vMAR, porque la fuente local no tiene metadatos Git; tampoco convierten `0.1.0` en versión estable. La aceptación de H01 no equivale a completar todas las capacidades de MP-F7 ni autoriza publicación remota.
