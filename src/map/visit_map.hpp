#pragma once

#include <vector>

namespace terracraft::map {

enum class RoomStatus {
    UNKNOWN,
    KNOW_NUMBER,
    VISIBLE,
    VISITED
};

class VisitMap {
private:
    std::vector<RoomStatus> roomStatuses;
    std::vector<std::vector<int>> neighbours;
    
};
}