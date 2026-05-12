#include "game_stats.hpp"
#include "../map/game_stats.hpp"

#include <stdexcept>

namespace terracraft::simulation {
GameStats::GameStats(const map::Dungeon &dungeon, int startFood) : dungeon(dungeon), startFood(startFood) {}

void GameStats::moveToRoom(const map::Room &room) {
    if (!dungeon.hasRoom(room)) {
        throw std::invalid_argument("room does not exist");
    }
    currentRoom = room.getNum();
}
}
