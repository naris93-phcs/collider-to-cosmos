cmake_minimum_required(VERSION 3.28)
project(ColliderToCosmos LANGUAGES CXX)

find_package(ROOT CONFIG REQUIRED COMPONENTS Core Hist RIO Tree)

set(CTC_HEPTOOLS_ROOT "${PROJECT_SOURCE_DIR}/MG5_aMC_v3_8_0/HEPTools"
    CACHE PATH "Optional MadGraph HEPTools installation")
set(CTC_FASTJET_ROOT "" CACHE PATH "FastJet installation prefix")
set(CTC_HEPMC_ROOT "" CACHE PATH "HepMC 2 installation prefix")
set(CTC_PYTHIA8_ROOT "" CACHE PATH "Pythia 8 installation prefix")

find_path(CTC_FASTJET_INCLUDE_DIR fastjet/ClusterSequence.hh
          HINTS "${CTC_FASTJET_ROOT}/include" "$ENV{CONDA_PREFIX}/include" REQUIRED)
find_library(CTC_FASTJET_LIBRARY fastjet
             HINTS "${CTC_FASTJET_ROOT}/lib" "$ENV{CONDA_PREFIX}/lib" REQUIRED)
find_library(CTC_FASTJETTOOLS_LIBRARY fastjettools
             HINTS "${CTC_FASTJET_ROOT}/lib" "$ENV{CONDA_PREFIX}/lib" REQUIRED)
# Prefer the validated HEPTools installations over a different Conda version.
find_path(CTC_HEPMC_INCLUDE_DIR HepMC/GenEvent.h
          HINTS "${CTC_HEPMC_ROOT}/include" "${CTC_HEPTOOLS_ROOT}/hepmc/include" NO_DEFAULT_PATH)
find_path(CTC_HEPMC_INCLUDE_DIR HepMC/GenEvent.h REQUIRED)
find_library(CTC_HEPMC_LIBRARY HepMC
             HINTS "${CTC_HEPMC_ROOT}/lib" "${CTC_HEPTOOLS_ROOT}/lib"
                   "${CTC_HEPTOOLS_ROOT}/hepmc/lib" NO_DEFAULT_PATH)
find_library(CTC_HEPMC_LIBRARY HepMC REQUIRED)
find_path(CTC_PYTHIA8_INCLUDE_DIR Pythia8/Pythia.h
          HINTS "${CTC_PYTHIA8_ROOT}/include" "${CTC_HEPTOOLS_ROOT}/pythia8/include" NO_DEFAULT_PATH)
find_path(CTC_PYTHIA8_INCLUDE_DIR Pythia8/Pythia.h REQUIRED)
find_library(CTC_PYTHIA8_LIBRARY pythia8
             HINTS "${CTC_PYTHIA8_ROOT}/lib" "${CTC_HEPTOOLS_ROOT}/pythia8/lib" NO_DEFAULT_PATH)
find_library(CTC_PYTHIA8_LIBRARY pythia8 REQUIRED)
find_path(CTC_PYTHIA8_XML_DIR Index.xml
          HINTS "${CTC_PYTHIA8_ROOT}/share/Pythia8/xmldoc"
                "${CTC_HEPTOOLS_ROOT}/pythia8/share/Pythia8/xmldoc" ENV PYTHIA8DATA NO_DEFAULT_PATH)
find_path(CTC_PYTHIA8_XML_DIR Index.xml PATH_SUFFIXES share/Pythia8/xmldoc REQUIRED)

add_executable(particle_level analysis/particle_level.cpp)
target_compile_features(particle_level PRIVATE cxx_std_17)
target_include_directories(particle_level BEFORE PRIVATE
    "${CTC_PYTHIA8_INCLUDE_DIR}" "${CTC_HEPMC_INCLUDE_DIR}" "${CTC_FASTJET_INCLUDE_DIR}")
target_link_libraries(particle_level PRIVATE
    ROOT::Core ROOT::Hist ROOT::RIO ROOT::Tree
    "${CTC_FASTJETTOOLS_LIBRARY}" "${CTC_FASTJET_LIBRARY}" "${CTC_HEPMC_LIBRARY}" "${CTC_PYTHIA8_LIBRARY}")
target_compile_definitions(particle_level PRIVATE LIFETIME_PYTHIA_XML="${CTC_PYTHIA8_XML_DIR}")
