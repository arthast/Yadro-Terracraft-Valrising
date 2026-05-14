#include "dungeon.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>
#include <utility>

namespace terracraft::map {
Dungeon::Dungeon(std::vector<Room> rooms) : rooms(std::move(rooms)) {
    // После сортировки номер комнаты совпадает с индексом в массиве.
    std::sort(this->rooms.begin(), this->rooms.end(),
              [](const Room &lhs, const Room &rhs) {
                  return lhs.getNum() < rhs.getNum();
              }
    );
}

const std::vector<Room> &Dungeon::getRooms() const {
    return rooms;
}

const Room &Dungeon::getRoom(int num) const {
    if (num < 0 || num >= countRooms()) {
        throw std::out_of_range("room does not exist");
    }

    return rooms[static_cast<std::size_t>(num)];
}

int Dungeon::countRooms() const {
    return static_cast<int>(rooms.size());
}

bool Dungeon::hasRoom(int num) const {
    return num >= 0 && num < countRooms();
}

bool Dungeon::hasRoom(const Room &room) const {
    return hasRoom(static_cast<int>(room.getNum()));
}
}
