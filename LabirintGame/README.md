Автор: Куренков Всеволод Михайлович

Запуск:
Компилятор: g++ (GCC) / MSVC 2022, стандарт C++17.
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Entity.cpp Player.cpp Door.cpp Maze.cpp Game.cpp -o maze_escape
./maze_escape
./maze_escape < win.txt

Файлы:
main.cpp - создает Game и запускает
Position.hpp - координаты x, y
Entity - позиция и символ, база для остальных
Player - игрок, ключи, шаги
Door - дверь и ее открытие
Maze — карта и клетки
Game — ввод, команды, вывод

win.txt — сценарий 9
Сценарии 1–11 - проходятся