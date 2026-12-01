#pragma once

#include "Entity.hpp"
#include "Player.hpp"

class Door : public Entity {
public:
    explicit Door(Position position);

    bool IsOpen() const;
    bool TryOpen(Player& player);

private:
    bool isOpen_;
};
