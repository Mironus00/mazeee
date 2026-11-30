#ifndef MAZE_ESCAPE_ENTITY_HPP
#define MAZE_ESCAPE_ENTITY_HPP

#include "Position.hpp"

class Entity {
public:
    Entity(Position position, char symbol);

    Position GetPosition() const;
    char GetSymbol() const;

protected:
    void SetPosition(Position position);

private:
    Position position_;
    char symbol_;
};

#endif
