#ifndef MAZE_ESCAPE_MAZE_HPP
#define MAZE_ESCAPE_MAZE_HPP

#include "Position.hpp"

constexpr int MazeWidth = 11;
constexpr int MazeHeight = 7;

class Maze {
public:
    Maze();

    bool IsInside(Position position) const;
    char GetCell(Position position) const;
    void RemoveKey(Position position);

private:
    char cells_[MazeHeight][MazeWidth + 1];
};

#endif
