#include <queue>
#include <utility>

#include "visit_map.hpp"

namespace terracraft::map {
VisitMap::VisitMap(int countRooms)
    : countRooms(countRooms),
      roomStatuses(countRooms, RoomStatus::UNKNOWN),
      neighbours(countRooms) {
}

int VisitMap::statusIndex(RoomStatus status) const {
    return static_cast<int>(status);
}

void VisitMap::setStatusAtLeast(int roomNum, RoomStatus status) {
    if (statusIndex(roomStatuses[roomNum]) < statusIndex(status)) {
        roomStatuses[roomNum] = status;
    }
}

void VisitMap::visitRoom(const Dungeon &dungeon, int roomNum) {
    roomStatuses[roomNum] = RoomStatus::VISITED;

    neighbours[roomNum] = dungeon.getRoom(roomNum).getNeighbours();

    // После входа в комнату раскрываем видимые и известные комнаты.
    std::queue<std::pair<int, int> > queue;
    queue.push(std::make_pair(roomNum, 0));
    while (!queue.empty()) {
        auto [currentRoom, distance] = queue.front();
        queue.pop();

        for (auto neighbour: dungeon.getRoom(currentRoom).getNeighbours()) {
            if (distance == 0) {
                setStatusAtLeast(neighbour, RoomStatus::VISIBLE);
                queue.push(std::make_pair(neighbour, distance + 1));
                neighbours[neighbour] = dungeon.getRoom(neighbour).getNeighbours();
            } else if (distance == 1) {
                setStatusAtLeast(neighbour, RoomStatus::KNOW_NUMBER);
            }
        }
    }
}

bool VisitMap::isVisited(int roomNum) const {
    return roomStatuses[roomNum] == RoomStatus::VISITED;
}

bool VisitMap::isKnown(int roomNum) const {
    return roomStatuses[roomNum] != RoomStatus::UNKNOWN;
}

bool VisitMap::isVisible(int roomNum) const {
    return roomStatuses[roomNum] == RoomStatus::VISIBLE;
}

int VisitMap::roomCount() const {
    return countRooms;
}

const std::vector<int> &VisitMap::getNeighbours(int roomNum) const {
    return neighbours[roomNum];
}
}
