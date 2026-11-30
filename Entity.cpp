#include "Entity.hpp"

Entity::Entity(Position position, char symbol)
    : position_(position), symbol_(symbol) {
}

Position Entity::GetPosition() const {
    return position_;
}

char Entity::GetSymbol() const {
    return symbol_;
}

void Entity::SetPosition(Position position) {
    position_ = position;
}
