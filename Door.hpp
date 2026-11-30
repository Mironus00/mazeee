#ifndef MAZE_ESCAPE_DOOR_HPP
#define MAZE_ESCAPE_DOOR_HPP

#include "Entity.hpp"

class Player;

class Door : public Entity {
public:
    explicit Door(Position position);

    bool IsOpen() const;
    bool TryOpen(Player& player);

private:
    bool isOpen_;
};

#endif
