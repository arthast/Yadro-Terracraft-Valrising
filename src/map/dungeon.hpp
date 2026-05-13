#pragma once

#include "room.hpp"

#include <vector>

namespace terracraft::map {
class Dungeon {
private:
    std::vector<Room> rooms;

public:
    Dungeon() = default;

    explicit Dungeon(std::vector<Room> rooms);

    const std::vector<Room> &getRooms() const;

    const Room &getRoom(int id) const;

    int countRooms() const;

    bool hasRoom(int id) const;

    bool hasRoom(const Room &room) const;
};
}
