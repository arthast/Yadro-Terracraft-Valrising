#pragma once

#include "../map/room.hpp"
#include "../map/dungeon.hpp"

#include <vector>

namespace terracraft::simulation {
class GameStats {
private:
    const map::Dungeon &dungeon;

    int currentRoom = 0;
    int currentFood;

    resource::Resources collected;
    std::vector<resource::Resources> remainingResources;
    std::vector<resource::Resources> collectedResources;
    std::vector<int> collectActionsByRoom;

public:
    GameStats(const map::Dungeon &dungeon, int startFood);

    void moveToRoom(const map::Room &room);

    int collectResource(resource::ResourceType type);

    int getCurrentRoom() const;

    int getCurrentFood() const;

    const resource::Resources &getCollectedResources() const;

    const resource::Resources &getRemainingResources() const;
};
}
