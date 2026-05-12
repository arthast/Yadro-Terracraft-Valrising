#pragma once

#include "../map/room.hpp"
#include "../map/dungeon.hpp"

#include <vector>

namespace terracraft::simulation {
class GameStats {
private:
    int currentRoom = 0;
    int startFood;
    int currentFood;

    resource::Resources collected;
    std::vector<resource::Resources> remainingResources;
    std::vector<resource::Resources> collectedResources;

public:
    GameStats(const map::Dungeon &dungeon, int startFood);

    void moveToRoom(const map::Room &room);

    int collectResource(resource::ResourceType type, int quantity);

    int getCurrentRoom() const;

    int getCurrentFood() const;

    resource::Resources getCollectedResources() const;

    resource::Resources getRemainingResources() const;
};
}
