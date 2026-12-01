#pragma once

#include <string>

#include "Door.hpp"
#include "Maze.hpp"
#include "Player.hpp"

class Game {
public:
    Game();
    int Run();

private:
    enum class Status {
        Running,
        Won,
        Quit
    };

    void HandleCommand(const std::string& command);
    void TryMove(int dx, int dy);
    void PrintState() const;

    Maze maze_;
    Player player_;
    Door door_;
    Status status_;
};
