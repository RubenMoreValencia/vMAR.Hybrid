# vMAR.Hybrid

**vMAR.Hybrid** is the vMAR ecosystem component for mode-based dynamical systems and event-triggered transitions. It belongs to **MP-F7 / SPEC-10** in the Master Plan.

This candidate composes vMAR's continuous integrator through `vmar_step`. Hybrid selects the field for the active mode, detects guard crossings, localizes event time, and applies the user-provided reset.

## H01 scope

H01 proposes one explicit step in the active mode. If a guard crosses zero, Hybrid localizes the first detected event, applies its reset, and returns the new state and mode. Otherwise it returns the proposed endpoint. The caller controls subsequent steps and the horizon. The contract supports configurable state dimension, guard directions, event priorities, and errors that leave output buffers unchanged.

## Boundaries

Hybrid does not implement another integrator. H01 does not solve DAEs, contact, friction, impulses, complementarity, planning, or optimization. Bisection detects crossings observed at step endpoints; it cannot guarantee detection of multiple crossings within one step or certify global stability.

## Dependency and status

Requires vMAR 0.2.0 with `include/vmar/vmar.h`, `vmar_step`, and CMake target `vmar::core`. H01 passed local macOS acceptance: vMAR CTest 26/26; Hybrid Release and ASan/UBSan 1/1 each; installed consumer, public symbols, independent R oracle, and SHA-256 checks passed. The local vMAR source has no Git metadata.

`0.1.0` remains an unpublished candidate. Local H01 acceptance does not complete all of MP-F7 or imply a release. See [acceptance status](docs/ESTADO_ACEPTACION.md) and [H01 results](docs/RESULTADOS_H01_MACOS.md).
