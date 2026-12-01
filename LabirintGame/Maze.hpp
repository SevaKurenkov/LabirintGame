#pragma once

#include "Position.hpp"

class Maze {
public:
    static constexpr int row = 7;
    static constexpr int col = 11;

    Maze();

    bool IsInside(Position position) const;
    char GetCell(Position position) const;
    void RemoveKey(Position position);

private:
    char cells_[row][col];
};
