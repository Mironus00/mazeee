#include "Game.hpp"

#include <iostream>

Game::Game()
    : maze_(), player_({1, 1}), door_({5, 3}), status_(Status::RUNNING) {
}

int Game::Run() {
    std::cout << "MAZE_ESCAPE\n";
    PrintState();

    while (status_ == Status::RUNNING) {
        std::cout << "COMMAND\n";
        std::string command;
        Event event = Event::INPUT_END;

        if (!std::getline(std::cin, command)) {
            status_ = Status::QUIT;
            event = Event::INPUT_END;
        } else {
#if !defined(_WIN32)
            if (!std::cin.eof() && !command.empty() && command.back() == '\r') {
                command.pop_back();
            }
#endif
            event = ProcessCommand(command);
        }

        PrintEvent(event);
        PrintState();
    }

    return 0;
}

Game::Event Game::ProcessCommand(const std::string& command) {
    if (command.size() != 1) {
        return Event::INVALID_COMMAND;
    }

    switch (command[0]) {
    case 'W':
    case 'w':
        return TryMove(0, -1);
    case 'A':
    case 'a':
        return TryMove(-1, 0);
    case 'S':
    case 's':
        return TryMove(0, 1);
    case 'D':
    case 'd':
        return TryMove(1, 0);
    case 'Q':
    case 'q':
        status_ = Status::QUIT;
        return Event::QUIT;
    default:
        return Event::INVALID_COMMAND;
    }
}

Game::Event Game::TryMove(int dx, int dy) {
    const Position current = player_.GetPosition();
    const Position target{current.x + dx, current.y + dy};

    if (!maze_.IsInside(target)) {
        return Event::BLOCKED;
    }

    const char cell = maze_.GetCell(target);
    if (cell == '#') {
        return Event::BLOCKED;
    }

    bool openedNow = false;
    const Position doorPosition = door_.GetPosition();
    if (target.x == doorPosition.x && target.y == doorPosition.y) {
        const bool wasOpen = door_.IsOpen();
        if (!door_.TryOpen(player_)) {
            return Event::LOCKED;
        }
        openedNow = !wasOpen;
    }

    player_.MoveTo(target);

    if (cell == 'K') {
        player_.CollectKey();
        maze_.RemoveKey(target);
        return Event::KEY_COLLECTED;
    }

    if (cell == 'E') {
        status_ = Status::WON;
        return Event::WON;
    }

    return openedNow ? Event::DOOR_OPENED : Event::MOVED;
}

void Game::PrintEvent(Event event) const {
    std::cout << "EVENT ";
    switch (event) {
    case Event::MOVED:
        std::cout << "MOVED";
        break;
    case Event::BLOCKED:
        std::cout << "BLOCKED";
        break;
    case Event::LOCKED:
        std::cout << "LOCKED";
        break;
    case Event::KEY_COLLECTED:
        std::cout << "KEY_COLLECTED";
        break;
    case Event::DOOR_OPENED:
        std::cout << "DOOR_OPENED";
        break;
    case Event::WON:
        std::cout << "WON";
        break;
    case Event::INVALID_COMMAND:
        std::cout << "INVALID_COMMAND";
        break;
    case Event::QUIT:
        std::cout << "QUIT";
        break;
    case Event::INPUT_END:
        std::cout << "INPUT_END";
        break;
    }
    std::cout << '\n';
}

void Game::PrintState() const {
    const Position playerPosition = player_.GetPosition();
    const Position doorPosition = door_.GetPosition();

    std::cout << "MAP\n";
    for (int y = 0; y < MazeHeight; ++y) {
        for (int x = 0; x < MazeWidth; ++x) {
            if (x == playerPosition.x && y == playerPosition.y) {
                std::cout << player_.GetSymbol();
            } else if (!door_.IsOpen() && x == doorPosition.x && y == doorPosition.y) {
                std::cout << door_.GetSymbol();
            } else {
                std::cout << maze_.GetCell({x, y});
            }
        }
        std::cout << '\n';
    }

    std::cout << "KEYS " << player_.GetKeys() << '\n';
    std::cout << "STEPS " << player_.GetSteps() << '\n';
    std::cout << "STATUS ";
    switch (status_) {
    case Status::RUNNING:
        std::cout << "RUNNING";
        break;
    case Status::WON:
        std::cout << "WON";
        break;
    case Status::QUIT:
        std::cout << "QUIT";
        break;
    }
    std::cout << '\n';
}
