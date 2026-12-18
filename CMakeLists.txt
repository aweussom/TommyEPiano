# SPDX-License-Identifier: GPL-3.0-or-later
# TommyEPiano - VST3 for Windows 11. Build: pwsh -File ..\..\common\build.ps1 elpiano\TommyEPiano
cmake_minimum_required(VERSION 3.25)
project(TommyEPiano VERSION 0.1.0 LANGUAGES C CXX RC)
include(../../common/cmake/TommyInstrument.cmake)

# Both engines call themselves pmp::Engine: each is a library of its own with the namespace renamed, so the copied sources stay
# untouched (engine/UPSTREAM.md)
foreach(engine tines reeds)
  set(designer tine_designer)
  if(engine STREQUAL "reeds")
    set(designer reed_designer)
  endif()
  set(core engine/${engine}/src/core)
  add_library(${engine} STATIC ${core}/params.cpp ${core}/${designer}.cpp ${core}/key_voice.cpp ${core}/engine.cpp
    engine/adapters/${engine}_engine.cpp)
  target_include_directories(${engine} PRIVATE engine/${engine}/src)
  target_compile_definitions(${engine} PRIVATE pmp=pmp_${engine})
  tommy_engine_options(${engine})
endforeach()

tommy_hybrid_engine(BANKS engine/banks/clav.bank)

# the FM core of Dexed, untouched; its short class names are renamed so that they meet nobody else's
file(GLOB msfa engine/fm/msfa/*.cc)
add_library(fm STATIC ${msfa} engine/adapters/fm_engine.cpp)
target_include_directories(fm PRIVATE engine/fm)
target_compile_definitions(fm PRIVATE Env=MsfaEnv Sin=MsfaSin Exp2=MsfaExp2 Tanh=MsfaTanh)
tommy_engine_options(fm)

add_library(layer STATIC engine/adapters/layer_engine.cpp) # Rhodes and FM together
target_link_libraries(layer PRIVATE tines fm)
tommy_engine_options(layer)

add_library(engines INTERFACE)
target_link_libraries(engines INTERFACE tines reeds hybrid fm layer)
tommy_instrument(TommyEPiano CODE TmTn ENGINE engines SOURCES product/Product.cpp)
