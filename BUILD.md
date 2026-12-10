# Сборка Nova Messenger для Windows

## Что нужно один раз
1. **Visual Studio 2022** (Community, бесплатная). При установке отметьте
   «Разработка классических приложений на C++». CMake идёт в комплекте.
2. **Git**: https://git-scm.com
3. **WebView2 Runtime**: на Windows 10/11 обычно уже есть вместе с Edge.
   Если нет: https://developer.microsoft.com/microsoft-edge/webview2

## Установка vcpkg (менеджер библиотек)
Откройте «Командную строку разработчика для VS 2022» и выполните:

    git clone https://github.com/microsoft/vcpkg C:\vcpkg
    C:\vcpkg\bootstrap-vcpkg.bat

## Сборка
Перейдите в папку проекта (где лежит CMakeLists.txt):

    cd путь\к\NovaCpp
    cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
    cmake --build build --config Release

Первая сборка долгая: vcpkg скачивает и собирает библиотеки.

## Результат
Программа: `build\Release\NovaMessenger.exe`

Если при запуске пишет, что не найден `WebView2Loader.dll`, скопируйте этот файл
из папки `build\vcpkg_installed\...\bin` (или найдите поиском) в папку рядом с
`NovaMessenger.exe`.

## Если мессенджер не открывается
В `src/main.cpp` проверьте строку `kAppUrl`: это должна быть ваша ссылка на
GitHub Pages.
