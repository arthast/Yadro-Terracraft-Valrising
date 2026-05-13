#include "simulation.hpp"

#include <algorithm>
#include <stdexcept>

namespace terracraft::simulation {
namespace {
    constexpr int START_ROOM = 0;

    bool areNeighbours(const map::Room &room, int nextRoom) {
        const auto &neighbours = room.getNeighbours();
        return std::binary_search(neighbours.begin(), neighbours.end(), nextRoom);
    }
}

Simulation::Simulation(
    const map::Dungeon &dungeon,
    int startFood,
    bot::BaseBot &bot,
    resource::ResourceType targetResource
) : dungeon(dungeon),
    game_stats(dungeon, startFood),
    visit_map(dungeon.countRooms()),
    bot(bot),
    costs_(targetResource),
    writer() {
}

BotView Simulation::buildBotView() const {
    return BotView(
        game_stats.getCurrentRoom(),
        game_stats.getCurrentFood(),
        START_ROOM,
        visit_map,
        game_stats.getRemainingResources()
    );
}

int Simulation::totalCost() const {
    const resource::Resources &collected = game_stats.getCollectedResources();

    int total = 0;
    for (resource::ResourceType type: resource::RESOURCE_TYPES) {
        total += collected.quantity(type) * costs_.quantity(type);
    }
    return total;
}

void Simulation::writeStateIfNeeded() {
    int currentRoom = game_stats.getCurrentRoom();
    // По ТЗ после возврата в стартовую комнату state не пишется.
    if (currentRoom != START_ROOM) {
        writer.writeState(currentRoom, game_stats.getRemainingResources());
    }
}

void Simulation::applyAction(const Action &action) {
    switch (action.type) {
        case ActionType::GO: {
            int currentRoom = game_stats.getCurrentRoom();
            const map::Room &room = dungeon.getRoom(currentRoom);
            if (!areNeighbours(room, action.roomNum)) {
                throw std::invalid_argument("target room is not adjacent");
            }

            game_stats.moveToRoom(dungeon.getRoom(action.roomNum));
            writer.writeGo(action.roomNum);
            visit_map.visitRoom(dungeon, action.roomNum);
            writeStateIfNeeded();
            break;
        }
        case ActionType::COLLECT: {
            int collected = game_stats.collectResource(action.resourceType);
            if (collected > 0) {
                writer.writeCollect(action.resourceType);
                visit_map.visitRoom(dungeon, game_stats.getCurrentRoom());
                writeStateIfNeeded();
            }
            break;
        }
        case ActionType::UNKNOWN:
            break;
    }
}

void Simulation::run() {
    visit_map.visitRoom(dungeon, START_ROOM);

    bool leftStart = false;
    while (true) {
        Action action = bot.decide(buildBotView());
        if (action.type == ActionType::UNKNOWN) {
            break;
        }

        applyAction(action);

        if (game_stats.getCurrentRoom() != START_ROOM) {
            leftStart = true;
        } else if (leftStart) {
            break;
        }
    }

    writer.writeResult(game_stats.getCollectedResources(), totalCost());
}
}
