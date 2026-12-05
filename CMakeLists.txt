cmake_minimum_required(VERSION 3.16)
project(network CXX)  # Nome del progetto

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Trova SFML
find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

# Aggiungi i file sorgente reali per l'app principale (senza test.cpp)
add_executable(network
    main.cpp
    tools.cpp
    matrix.cpp
    convergence.cpp
)

# Linka SFML per l'app principale
target_link_libraries(network PRIVATE sfml-graphics sfml-window sfml-system)

# Abilita supporto ai test
enable_testing()

# Crea eseguibile per i test
add_executable(tests
    test.cpp
    tools.cpp
    matrix.cpp
    convergence.cpp
)

# Linka SFML anche ai test (nel caso i sorgenti lo usino)
target_link_libraries(tests PRIVATE sfml-graphics sfml-window sfml-system)

# Registra i test per ctest
add_test(NAME mytests COMMAND tests)

# Copia la cartella assets (immagini, dati, ecc.) nella build
file(COPY ${CMAKE_SOURCE_DIR}/images DESTINATION ${CMAKE_BINARY_DIR})