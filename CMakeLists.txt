cmake_minimum_required(VERSION 3.20)
project(NovaMessenger LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Русский текст в main.cpp: читать исходник как UTF-8
if(MSVC)
    add_compile_options(/utf-8)
endif()

# Библиотеки ставятся через vcpkg (см. vcpkg.json)
find_package(unofficial-webview2 CONFIG REQUIRED)
find_package(wil CONFIG REQUIRED)

# WIN32 = окно без чёрной консоли
add_executable(NovaMessenger WIN32 src/main.cpp)

target_compile_definitions(NovaMessenger PRIVATE UNICODE _UNICODE)

target_link_libraries(NovaMessenger PRIVATE
    unofficial::webview2::webview2
    WIL::WIL
    ole32 shell32 user32
)
