# arkanoid
сборка:
mkdir build
cd build
cmake .. -DSFML_DIR="C:/SFML/SFML-3.1.0/lib/cmake/SFML"
cmake --build .

Копирование DLL (один раз, после сборки):
copy "C:\SFML\SFML-3.1.0\bin\sfml-graphics-d-3.dll" "build\Debug\"
copy "C:\SFML\SFML-3.1.0\bin\sfml-window-d-3.dll"   "build\Debug\"
copy "C:\SFML\SFML-3.1.0\bin\sfml-system-d-3.dll"   "build\Debug\"

Запуск:
build\Debug\arkanoid.exe — двойной клик.
