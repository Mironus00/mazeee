#ifndef MAZE_ESCAPE_PLAYER_HPP
#define MAZE_ESCAPE_PLAYER_HPP

#include "Entity.hpp"

class Player : public Entity {
public:
    explicit Player(Position position);

    int GetKeys() const;
    unsigned long long GetSteps() const;
    void MoveTo(Position position);
    void CollectKey();
    bool UseKey();

private:
    int keys_;
    unsigned long long steps_;
};

#endif
