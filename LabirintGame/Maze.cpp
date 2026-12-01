#include "Maze.hpp"

Maze::Maze() {
    const char source[row][col + 1] = {
        "###########",
        "#P..#....E#",
        "#.#.#.###.#",
        "#.#..D....#",
        "#.###.###.#",
        "#K....#...#",
        "###########"
    };

    for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
            char cell = source[i][j];

            if (cell == 'P' || cell == 'D') {
                cell = '.';
            }

            cells_[i][j] = cell;
        }
    }
}

bool Maze::IsInside(Position position) const {
    return position.x >= 0 && position.x < col
        && position.y >= 0 && position.y < row;
}

char Maze::GetCell(Position position) const {
    if (!IsInside(position)) {
        return '#';
    }

    return cells_[position.y][position.x];
}

void Maze::RemoveKey(Position position) {
    if (IsInside(position) && cells_[position.y][position.x] == 'K') {
        cells_[position.y][position.x] = '.';
    }
}
