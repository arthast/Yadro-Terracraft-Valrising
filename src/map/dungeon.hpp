#pragma once

#include "room.hpp"

#include <vector>

namespace terracraft::map {
class Dungeon {
private:
    std::vector<map::Room> rooms;

public:
    const std::vector<map::Room> &getRooms() const;

    int countRooms() const;

    bool hasRoom(const map::Room &room) const;
};
}
