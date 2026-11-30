#include "Player.hpp"

Player::Player(Position position)
    : Entity(position, 'P'), keys_(0), steps_(0) {
}

int Player::GetKeys() const {
    return keys_;
}

unsigned long long Player::GetSteps() const {
    return steps_;
}

void Player::MoveTo(Position position) {
    const Position current = GetPosition();
    if (current.x != position.x || current.y != position.y) {
        SetPosition(position);
        ++steps_;
    }
}

void Player::CollectKey() {
    ++keys_;
}

bool Player::UseKey() {
    if (keys_ == 0) {
        return false;
    }

    --keys_;
    return true;
}
