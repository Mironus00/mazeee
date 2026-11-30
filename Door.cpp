#include "Door.hpp"
#include "Player.hpp"

Door::Door(Position position)
    : Entity(position, 'D'), isOpen_(false) {
}

bool Door::IsOpen() const {
    return isOpen_;
}

bool Door::TryOpen(Player& player) {
    if (isOpen_) {
        return true;
    }

    if (!player.UseKey()) {
        return false;
    }

    isOpen_ = true;
    return true;
}
