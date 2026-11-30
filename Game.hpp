#ifndef MAZE_ESCAPE_GAME_HPP
#define MAZE_ESCAPE_GAME_HPP

#include <string>

#include "Door.hpp"
#include "Maze.hpp"
#include "Player.hpp"

class Game {
public:
    Game();
    int Run();

private:
    enum class Status {
        RUNNING,
        WON,
        QUIT
    };

    enum class Event {
        MOVED,
        BLOCKED,
        LOCKED,
        KEY_COLLECTED,
        DOOR_OPENED,
        WON,
        INVALID_COMMAND,
        QUIT,
        INPUT_END
    };

    Event ProcessCommand(const std::string& command);
    Event TryMove(int dx, int dy);
    void PrintEvent(Event event) const;
    void PrintState() const;

    Maze maze_;
    Player player_;
    Door door_;
    Status status_;
};

#endif
