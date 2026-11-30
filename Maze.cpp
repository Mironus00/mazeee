#include "Maze.hpp"

Maze::Maze()
    : cells_{
          "###########",
          "#P..#....E#",
          "#.#.#.###.#",
          "#.#..D....#",
          "#.###.###.#",
          "#K....#...#",
          "###########"
      } {
    for (int y = 0; y < MazeHeight; ++y) {
        for (int x = 0; x < MazeWidth; ++x) {
            if (cells_[y][x] == 'P' || cells_[y][x] == 'D') {
                cells_[y][x] = '.';
            }
        }
    }
}

bool Maze::IsInside(Position position) const {
    return position.x >= 0 && position.x < MazeWidth
        && position.y >= 0 && position.y < MazeHeight;
}

char Maze::GetCell(Position position) const {
    if (!IsInside(position)) {
        return '#';
    }

    return cells_[position.y][position.x];
}

void Maze::RemoveKey(Position position) {
    if (IsInside(position) && cells_[position.y][position.x] == 'K') {
        cells_[position.y][position.x] = '.';
    }
}
