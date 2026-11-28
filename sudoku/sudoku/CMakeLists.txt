# CMakeList.txt: Projekt CMake pro sudoku, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (sudoku "sudoku.cpp" "sudoku.h" "funkce.cpp" "funkce.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET sudoku PROPERTY CXX_STANDARD 20)
endif()

# TODO: V případě potřeby přidejte testy a cíle instalace.
