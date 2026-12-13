# Aceptación local macOS — secuencia H01

La raíz de trabajo usada en esta sesión es `/Users/rubenmorevalencia/Desktop/vMAR_Proyecto`. Esta guía no presupone que vMAR haya sido instalado: la fuente local informada no tiene Git, pero expone el proyecto CMake y el target `vmar::core`. Usa un directorio de validación nuevo; no borres resultados anteriores.

## 1. Variables y configuración de vMAR

```sh
ROOT="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto"
HYBRID="$ROOT/vMAR.Hybrid"
VALIDACION="$ROOT/Validacion_vMAR_Hybrid_H01"
VMAR="$ROOT/vMAR"
mkdir -p "$VALIDACION"
test ! -e "$VALIDACION/vmar-build" || { echo "Ya existe vmar-build; detenerse y elegir una ruta nueva."; exit 2; }
cmake -S "$VMAR" -B "$VALIDACION/vmar-build" -DCMAKE_BUILD_TYPE=Release -DVMAR_BUILD_TESTS=ON -DCMAKE_INSTALL_PREFIX="$VALIDACION/vmar-install"
cmake --build "$VALIDACION/vmar-build" --parallel 4
ctest --test-dir "$VALIDACION/vmar-build" --output-on-failure
cmake --install "$VALIDACION/vmar-build"
```

No continuar si cualquiera de esos comandos falla. La configuración debe instalar `vMARConfig.cmake`, `vmar/vmar.h` y `vmar::core`.

## 2. Configuración, compilación y CTest de Hybrid

```sh
test ! -e "$VALIDACION/hybrid-build-release" || { echo "Ya existe hybrid-build-release; detenerse y elegir una ruta nueva."; exit 2; }
cmake -S "$HYBRID" -B "$VALIDACION/hybrid-build-release" -DCMAKE_PREFIX_PATH="$VALIDACION/vmar-install" -DCMAKE_BUILD_TYPE=Release -DHYBRID_BUILD_TESTS=ON
cmake --build "$VALIDACION/hybrid-build-release" --parallel 4
ctest --test-dir "$VALIDACION/hybrid-build-release" --output-on-failure
```

## 3. Sanitizadores

```sh
test ! -e "$VALIDACION/hybrid-build-sanitize" || { echo "Ya existe hybrid-build-sanitize; detenerse y elegir una ruta nueva."; exit 2; }
cmake -S "$HYBRID" -B "$VALIDACION/hybrid-build-sanitize" -DCMAKE_PREFIX_PATH="$VALIDACION/vmar-install" -DCMAKE_BUILD_TYPE=Debug -DHYBRID_ENABLE_SANITIZERS=ON -DHYBRID_BUILD_TESTS=ON
cmake --build "$VALIDACION/hybrid-build-sanitize" --parallel 4
ctest --test-dir "$VALIDACION/hybrid-build-sanitize" --output-on-failure
```

## 4. Instalación y consumidor externo

```sh
cmake --install "$VALIDACION/hybrid-build-release" --prefix "$VALIDACION/hybrid-install"
cmake -S "$HYBRID/examples/installed_consumer" -B "$VALIDACION/consumer-build" -DCMAKE_PREFIX_PATH="$VALIDACION/hybrid-install;$VALIDACION/vmar-install" -DCMAKE_BUILD_TYPE=Release
cmake --build "$VALIDACION/consumer-build" --parallel 4
"$VALIDACION/consumer-build/hybrid_external_consumer"
```

Resultado esperado del consumidor: `installed Hybrid consumer PASS`.
