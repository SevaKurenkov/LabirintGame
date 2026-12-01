#include "Player.hpp"

Player::Player(Position position)
    : Entity('P', position), keyCount_(0), stepCount_(0) {
}

int Player::GetKeyCount() const {
    return keyCount_;
}

int Player::GetStepCount() const {
    return stepCount_;
}

void Player::MoveTo(Position position) {
    SetPosition(position);
    ++stepCount_;
}

void Player::AddKey() {
    ++keyCount_;
}

bool Player::SpendKey() {
    if (keyCount_ <= 0) {
        return false;
    }
    else
    {
        --keyCount_;
        return true;
    }
}
