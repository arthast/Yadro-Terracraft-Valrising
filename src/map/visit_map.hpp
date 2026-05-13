#pragma once

#include <vector>

#include "dungeon.hpp"

namespace terracraft::map {
enum class RoomStatus {
    UNKNOWN = 0,
    KNOW_NUMBER = 1,
    VISIBLE = 2,
    VISITED = 3
};

class VisitMap {
private:
    int countRooms;

    std::vector<RoomStatus> roomStatuses;
    std::vector<std::vector<int> > neighbours;

    int statusIndex(RoomStatus status) const;

    void setStatusAtLeast(int roomNum, RoomStatus status);

public:
    explicit VisitMap(int countRooms);

    void visitRoom(const Dungeon &dungeon, int roomNum);

    bool isVisited(int roomNum) const;

    bool isKnown(int roomNum) const;

    bool isVisible(int roomNum) const;

    int roomCount() const;

    const std::vector<int> &getNeighbours(int roomNum) const;
};
}
