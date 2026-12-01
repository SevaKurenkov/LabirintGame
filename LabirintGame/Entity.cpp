#include "Entity.hpp"

Entity::Entity(char symbol, Position position)
    : position_(position), symbol_(symbol) {
}

char Entity::GetSymbol() const {
    return symbol_;
}

Position Entity::GetPosition() const {
    return position_;
}

void Entity::SetPosition(Position position) {
    position_ = position;
}
