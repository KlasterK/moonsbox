include(CMakeDependentOption)
project(simulationengine LANGUAGES C CXX VERSION 1.0.0)

option(SIMULATIONENGINE_BUILD_MINIZIPSAVECONTAINER
    "Find minizip and build minizipsavecontainer.cpp"
    ON
)
option(SIMULATIONENGINE_BUILD_PYTHON_BINDINGS
    "Require pybind11 and build Python bindings"
    OFF
)
cmake_dependent_option(SIMULATIONENGINE_SKIP_MINIZIP_REQUIREMENT
    "Don't try to find minizip include and library paths and delegate linking to further CMake code"
    OFF IS_TARGET_DESKTOP
    ON
)

add_library(simulationengine
    # Core
    core/materialdefs.hpp
    core/materialcontroller.hpp
    core/gamemap.hpp
    core/materialregistry.hpp               core/materialregistry.cpp
    # Algorithms
    algorithms/drawing.hpp                  algorithms/drawing.cpp
    algorithms/fastprng.hpp                 algorithms/fastprng.cpp
    algorithms/cksum.hpp                    algorithms/cksum.cpp
    # Simulation
    simulation/simulationmanager.hpp        simulation/simulationmanager.cpp
    # Serialization
    serialization/savecontainer.hpp
    serialization/saving.hpp                serialization/saving.cpp
    # Materials
    materials/allmaterials.hpp
    materials/absorbent.cpp
    materials/acid.cpp
    materials/aerogel.cpp
    materials/blackhole.cpp
    materials/dryice.cpp
    materials/fire.cpp
    materials/ice.cpp
    materials/lava.cpp
    materials/minus100k.cpp
    materials/plus100k.cpp
    materials/propane.cpp
    materials/pureglass.cpp
    materials/sand.cpp
    materials/space.cpp
    materials/steam.cpp
    materials/tap.cpp
    materials/unbreakablewall.cpp
    materials/nuclearsystem.cpp
    materials/water.cpp
    materials/dynamite.cpp
    materials/langtonant.cpp
)
target_include_directories(simulationengine PUBLIC ..)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(simulationengine PRIVATE -Wall -Wextra)
endif()

# Optional

if(SIMULATIONENGINE_BUILD_MINIZIPSAVECONTAINER)
    target_sources(simulationengine PRIVATE
        serialization/minizipsavecontainer.hpp  serialization/minizipsavecontainer.cpp
    )
    target_compile_definitions(simulationengine PUBLIC
        SIMULATIONENGINE_BUILD_MINIZIPSAVECONTAINER
    )

    if(NOT SIMULATIONENGINE_SKIP_MINIZIP_REQUIREMENT)
        find_path(MINIZIP_INCLUDE_DIR
            NAMES minizip/zip.h minizip/unzip.h
            REQUIRED
            DOC "Path to <minizip/zip.h> and <minizip/unzip.h>"
        )
        find_library(MINIZIP_LIBRARY
            NAMES minizip libminizip
            REQUIRED
            DOC "Path to minizip library"
        )
        target_include_directories(simulationengine PUBLIC ${MINIZIP_INCLUDE_DIR})
        target_link_libraries(simulationengine PUBLIC ${MINIZIP_LIBRARY})
    endif()
endif()

if(SIMULATIONENGINE_BUILD_PYTHON_BINDINGS)
    set_target_properties(simulationengine PROPERTIES POSITION_INDEPENDENT_CODE ON)

    find_package(Python 3.10 COMPONENTS Interpreter Development REQUIRED)
    set(PYBIND11_FINDPYTHON ON)
    find_package(pybind11 REQUIRED)

    pybind11_add_module(pysimulationengine python/pybind11module.cpp)
    target_link_libraries(pysimulationengine PUBLIC simulationengine)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")   
        target_compile_options(pysimulationengine PRIVATE -Wall -Wextra)
    endif()
endif()

