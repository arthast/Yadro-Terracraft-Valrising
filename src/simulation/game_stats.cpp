#include "game_stats.hpp"

#include <stdexcept>

namespace terracraft::simulation {
GameStats::GameStats(const map::Dungeon &dungeon, int startFood)
    : dungeon(dungeon), currentFood(startFood),
      remainingResources(static_cast<std::size_t>(dungeon.countRooms())),
      collectedResources(static_cast<std::size_t>(dungeon.countRooms())),
      collectActionsByRoom(static_cast<std::size_t>(dungeon.countRooms()), 0) {
    for (const auto &room: dungeon.getRooms()) {
        auto roomId = static_cast<std::size_t>(room.getNum());
        remainingResources[roomId] = room.getResources();
    }
}

void GameStats::moveToRoom(const map::Room &room) {
    if (!dungeon.hasRoom(room)) {
        throw std::invalid_argument("room does not exist");
    }
    if (currentFood <= 0) {
        throw std::invalid_argument("not enough food");
    }

    --currentFood;
    currentRoom = static_cast<int>(room.getNum());
}

int GameStats::collectResource(resource::ResourceType type) {
    auto roomId = static_cast<std::size_t>(currentRoom);
    int available = remainingResources[roomId].quantity(type);
    if (available <= 0) {
        return 0;
    }
    // Первый сбор в комнате бесплатный, следующие требуют еду.
    if (collectActionsByRoom[roomId] > 0) {
        if (currentFood <= 0) {
            throw std::invalid_argument("not enough food");
        }
        --currentFood;
    }
    ++collectActionsByRoom[roomId];

    remainingResources[roomId].set(type, 0);
    collectedResources[roomId].set(
        type,
        collectedResources[roomId].quantity(type) + available
    );
    collected.set(type, collected.quantity(type) + available);

    return available;
}

int GameStats::getCurrentRoom() const {
    return currentRoom;
}

int GameStats::getCurrentFood() const {
    return currentFood;
}

const resource::Resources &GameStats::getCollectedResources() const {
    return collected;
}

const resource::Resources &GameStats::getRemainingResources() const {
    return remainingResources[static_cast<std::size_t>(currentRoom)];
}
}
