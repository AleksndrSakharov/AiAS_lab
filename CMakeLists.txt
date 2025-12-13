cmake_minimum_required(VERSION 3.10)

project(AlgorithmComparison)

set(CMAKE_CXX_STANDARD 17)

set(SOURCES
    main.cpp    
    src/DSUArray.cpp
    src/DSUTree.cpp
    src/Graph.cpp
    src/Kruskal.cpp
    testkit/testkit.cpp
)

set(HEADERS
    testkit/testkit.h
    include/DSUArray.h
    include/DSUTree.h
    include/Graph.h
    include/Kruskal.h
)



add_executable(AlgorithmComparison main.cpp ${SOURCES} ${HEADERS})

target_include_directories(AlgorithmComparison PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_compile_options(AlgorithmComparison PRIVATE
    -march=native
    -ffast-math
    -ftree-vectorize
    -fpic
    -O3
)

target_compile_features(AlgorithmComparison PRIVATE cxx_std_17)