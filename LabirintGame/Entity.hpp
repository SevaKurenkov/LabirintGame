#pragma once

#include "Position.hpp"

class Entity {
public:
    Entity(char symbol, Position position);

    char GetSymbol() const;
    Position GetPosition() const;

protected:
    void SetPosition(Position position);

private:
    Position position_;
    char symbol_;
};
