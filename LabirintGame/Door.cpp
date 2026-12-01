#include "Door.hpp"

Door::Door(Position position)
    : Entity('D', position), isOpen_(false) {
}

bool Door::IsOpen() const {
    return isOpen_;
}

bool Door::TryOpen(Player& player) {
    if (isOpen_) {
        return true;
    }
    if (player.SpendKey()) {
        isOpen_ = true;
        return true;
    }
    else {
        return false;
    }
}
