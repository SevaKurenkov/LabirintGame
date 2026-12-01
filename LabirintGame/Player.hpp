#pragma once

#include "Entity.hpp"

class Player : public Entity {
public:
    explicit Player(Position position);

    int GetKeyCount() const;
    int GetStepCount() const;

    void MoveTo(Position position);
    void AddKey();
    bool SpendKey();

private:
    int keyCount_;
    int stepCount_;
};
