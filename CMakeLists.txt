cmake_minimum_required(VERSION 3.21)
project(vmar_hybrid VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(HYBRID_BUILD_TESTS "Build vMAR.Hybrid contract tests" ON)
option(HYBRID_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(HYBRID_ENABLE_SANITIZERS AND CMAKE_C_COMPILER_ID MATCHES "AppleClang|Clang|GNU")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

find_package(vMAR 0.2.0 EXACT CONFIG REQUIRED)
if(NOT TARGET vmar::core)
  message(FATAL_ERROR "vMAR 0.2.0 package does not export vmar::core")
endif()

include(CTest)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(vmar_hybrid src/hybrid.c)
add_library(vmar::hybrid ALIAS vmar_hybrid)
target_include_directories(vmar_hybrid PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_link_libraries(vmar_hybrid PUBLIC vmar::core)
target_compile_options(vmar_hybrid PRIVATE -Wall -Wextra -Werror -pedantic -fno-fast-math -ffp-contract=off)
set_target_properties(vmar_hybrid PROPERTIES VERSION ${PROJECT_VERSION} SOVERSION 0 EXPORT_NAME hybrid)

if(HYBRID_BUILD_TESTS AND BUILD_TESTING)
  add_executable(hybrid_contract tests/test_hybrid.c)
  target_link_libraries(hybrid_contract PRIVATE vmar::hybrid m)
  target_compile_options(hybrid_contract PRIVATE -Wall -Wextra -Werror -pedantic -fno-fast-math -ffp-contract=off)
  add_test(NAME hybrid_contract COMMAND hybrid_contract)
endif()

install(TARGETS vmar_hybrid EXPORT vMARHybridTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT vMARHybridTargets NAMESPACE vmar:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMARHybrid)
configure_package_config_file(cmake/vMARHybridConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/vMARHybridConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMARHybrid)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/vMARHybridConfigVersion.cmake
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/vMARHybridConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/vMARHybridConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMARHybrid)
