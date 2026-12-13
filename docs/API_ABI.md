# API / ABI H01

La API C pública se exporta mediante `include/vmar_hybrid/hybrid.h`; el target CMake es `vmar::hybrid`. La ABI inicial presenta estructuras por valor de puntero, callbacks C y memoria de trabajo del llamador. No hay objetos opacos ni asignación del heap en `vmar_hybrid_advance`.

La dimensión del estado es independiente de número de modos/eventos. Los modos y eventos son tablas inmutables durante la llamada. `vmar_hybrid_workspace_required(n)` devuelve `8*n` doubles. El consumidor debe mantener no solapados `workspace`, `state` y `next_state`, y proporcionar capacidades al menos `n`.

Estados de error: argumento, dimensión/modo, workspace, valor no finito, callback de campo, guarda, reinicio, no convergencia de localización e integrador vMAR. `vmar_hybrid_error_map` conserva clases compatibles con vMAR y agrupa códigos desconocidos en error de integrador.

Compatibilidad: paquete candidato `vMAR` 0.2.0 exacto y target `vmar::core`. Cambios incompatibles de estructuras o callbacks requieren incremento mayor de ABI. La versión 0.1.0 no se considera publicada.
