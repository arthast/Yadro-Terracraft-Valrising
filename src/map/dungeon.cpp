#pragma once

#include "dungeon.hpp"
#include "room.hpp"

#include <vector>

namespace terracraft::map {
const std::vector<room::Room> &Dungeon::getRooms() const {
    return rooms;
}

int Dungeon::countRooms() const {
    return static_cast<int>(rooms.size());
}

bool Dungeon::hasRoom(int id) const {
    for (auto &room : rooms) {
        if (room.id == id)
            return true;
    }
}
}
