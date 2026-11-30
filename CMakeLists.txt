cmake_minimum_required(VERSION 3.16)
project(KamusGimmickCpp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Temukan paket SDL2 (dipertahankan dari template repository)
find_package(SDL2 REQUIRED)

include_directories(
    include
    libs
    libs/imgui
    ${SDL2_INCLUDE_DIRS}
)

# Source struktur data, kamus, Easter Egg, dan UI (Grup 1)
set(CORE_SOURCES
    src/TextUtil.cpp
    src/RedBlackTree.cpp
    src/DictionaryData.cpp
    src/Dictionary.cpp
    src/BSODEasterEgg.cpp
    src/MatrixEasterEgg.cpp
    src/MemeEasterEgg.cpp
    src/GlitchEasterEgg.cpp
    src/TerminalEasterEgg.cpp
    src/AppUI.cpp
)

set(IMGUI_SOURCES
    libs/imgui/imgui.cpp
    libs/imgui/imgui_draw.cpp
    libs/imgui/imgui_tables.cpp
    libs/imgui/imgui_widgets.cpp
)

set(IMGUI_BACKEND_SOURCES
    libs/imgui/imgui_impl_sdl2.cpp
    libs/imgui/imgui_impl_sdlrenderer2.cpp
)

set(SOURCES
    src/main.cpp
    ${CORE_SOURCES}
    ${IMGUI_SOURCES}
    ${IMGUI_BACKEND_SOURCES}
)

add_executable(kamus_app ${SOURCES})

target_link_libraries(kamus_app PRIVATE
    ${SDL2_LIBRARIES}
    ${CMAKE_DL_LIBS}
)

# Test harness mandiri untuk RBT, Dictionary, dan polymorphism Easter Egg.
add_executable(kamus_tests
    tests/test_core.cpp
    ${CORE_SOURCES}
    ${IMGUI_SOURCES}
)
# Sama seperti aplikasi: SDL2main menyediakan entry point SDL_main di Windows.
target_link_libraries(kamus_tests PRIVATE
    ${SDL2_LIBRARIES}
    ${CMAKE_DL_LIBS}
)

enable_testing()
add_test(NAME core_tests
    COMMAND kamus_tests
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

# Salin folder data dan assets ke direktori build otomatis (dari template)
add_custom_command(TARGET kamus_app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/data
        $<TARGET_FILE_DIR:kamus_app>/data
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:kamus_app>/assets
)
