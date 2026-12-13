# Especificación de alcance — MP-F7 / SPEC-10

## Propósito

Representar una evolución dinámica continua por tramos, con un modo activo por tramo y transiciones gobernadas por eventos detectables. vMAR.Hybrid coordina la transición; vMAR conserva la responsabilidad de integrar el campo continuo.

## Requisitos H01

- H01-R1: seleccionar el campo de evolución por modo activo.
- H01-R2: consumir exclusivamente la operación `vmar_step` de vMAR para los pasos de integración.
- H01-R3: evaluar guardas de eventos con dirección de cruce configurable.
- H01-R4: localizar el cruce bracketed mediante bisección hasta tolerancia temporal o de guarda.
- H01-R5: resolver eventos simultáneos por menor tiempo localizado y, dentro de tolerancia, por menor valor entero de prioridad. El orden de declaración resuelve un empate restante.
- H01-R6: aplicar un reinicio y devolver el modo destino y el estado posterior. Como máximo se confirma un evento por llamada.
- H01-R7: exponer dimensiones, capacidades, memoria de trabajo y errores sin asignación dinámica del núcleo.
- H01-R8: devolver estado y resultado sin escribir salidas ante error. Callbacks deterministas y sin efectos laterales son requisito del contrato.

## Límites

No incluye solver DAE, detección de múltiples cruces dentro del mismo paso, contacto, impulsos, fricción, complementariedad, optimización, planificación ni política aprendida. No certifica estabilidad global ni sustituye un análisis de convergencia temporal.

## Contrato numérico

Se usa `double` IEEE cuando esté disponible. `step > 0`; `guard_tolerance >= 0`; `time_tolerance > 0`; iteraciones máximas positivas. La tolerancia de guarda se expresa en las unidades propias de esa función; la temporal, en la unidad de `time`. Método disponible según vMAR 0.2.0: Euler explícito o RK4 clásico. El usuario debe realizar estudio de refinamiento del paso y comprobar invariantes para su modelo.
