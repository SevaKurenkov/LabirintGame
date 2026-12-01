#include "Game.hpp"

#include <iostream>

Game::Game()
    : maze_(), player_(Position{1, 1}), door_(Position{5, 3}), status_(Status::Running) {
}

int Game::Run() {
    std::cout << "MAZE_ESCAPE\n";
    PrintState();

    std::string command;

    while (status_ == Status::Running) {
        std::cout << "COMMAND\n";

        if (!std::getline(std::cin, command)) {
            status_ = Status::Quit;
            std::cout << "EVENT INPUT_END\n";
            PrintState();
            break;
        }

        if (!command.empty() && command.back() == '\r') {
            command.pop_back();
        }

        HandleCommand(command);
        PrintState();
    }

    return 0;
}

void Game::HandleCommand(const std::string& command) {
    char symbol = '\0';

    if (command.size() == 1) {
        symbol = command[0];

        if (symbol >= 'a' && symbol <= 'z') {
            symbol = static_cast<char>(symbol - 'a' + 'A');
        }
    }

    switch (symbol) {
    case 'W':
        TryMove(0, -1);
        break;
    case 'A':
        TryMove(-1, 0);
        break;
    case 'S':
        TryMove(0, 1);
        break;
    case 'D':
        TryMove(1, 0);
        break;
    case 'Q':
        status_ = Status::Quit;
        std::cout << "EVENT QUIT\n";
        break;
    default:
        std::cout << "EVENT INVALID_COMMAND\n";
        break;
    }
}

void Game::TryMove(int dx, int dy) {
    const Position current = player_.GetPosition();
    const Position target{current.x + dx, current.y + dy};

    if (!maze_.IsInside(target) || maze_.GetCell(target) == '#') {
        std::cout << "EVENT BLOCKED\n";
        return;
    }

    const Position doorPosition = door_.GetPosition();

    if (target.x == doorPosition.x && target.y == doorPosition.y) {
        const bool wasOpen = door_.IsOpen();

        if (!door_.TryOpen(player_)) {
            std::cout << "EVENT LOCKED\n";
            return;
        }

        player_.MoveTo(target);
        std::cout << (wasOpen ? "EVENT MOVED\n" : "EVENT DOOR_OPENED\n");
        return;
    }

    const char cell = maze_.GetCell(target);
    player_.MoveTo(target);

    if (cell == 'K') {
        maze_.RemoveKey(target);
        player_.AddKey();
        std::cout << "EVENT KEY_COLLECTED\n";
    } else if (cell == 'E') {
        status_ = Status::Won;
        std::cout << "EVENT WON\n";
    } else {
        std::cout << "EVENT MOVED\n";
    }
}

void Game::PrintState() const {
    std::cout << "MAP\n";

    const Position playerPosition = player_.GetPosition();
    const Position doorPosition = door_.GetPosition();

    for (int i = 0; i < Maze::row; ++i) {
        for (int j = 0; j < Maze::col; ++j) {
            const Position position{j, i};
            char symbol = maze_.GetCell(position);

            if (!door_.IsOpen() && j == doorPosition.x && i == doorPosition.y) {
                symbol = door_.GetSymbol();
            }

            if (j == playerPosition.x && i == playerPosition.y) {
                symbol = player_.GetSymbol();
            }

            std::cout << symbol;
        }

        std::cout << '\n';
    }

    std::cout << "KEYS " << player_.GetKeyCount() << '\n';
    std::cout << "STEPS " << player_.GetStepCount() << '\n';
    std::cout << "STATUS ";

    if (status_ == Status::Won) {
        std::cout << "WON\n";
    } else if (status_ == Status::Quit) {
        std::cout << "QUIT\n";
    } else {
        std::cout << "RUNNING\n";
    }
}
