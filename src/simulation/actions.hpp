#pragma once

#include "../resources/resource.hpp"

namespace terracraft::map {
class VisitMap;
}

namespace terracraft::simulation {
enum class ActionType {
    GO,
    COLLECT,
    UNKNOWN
};

struct Action {
    ActionType type;
    int roomNum;
    resource::ResourceType resourceType;

    Action() : type(ActionType::UNKNOWN), roomNum(-1), resourceType(resource::ResourceType::UNKNOWN) {}
    Action(int num) : type(ActionType::GO), roomNum(num), resourceType(resource::ResourceType::UNKNOWN) {}
    Action(resource::ResourceType res) : type(ActionType::COLLECT), roomNum(-1), resourceType(res) {}
};

struct BotView {
    int currentRoom;
    int currentFood;
    int startRoom;
    const map::VisitMap &visitMap;
    const resource::Resources &currentRoomResources;

    BotView(
        int currentRoom,
        int currentFood,
        int startRoom,
        const map::VisitMap &visitMap,
        const resource::Resources &currentRoomResources
    ) : currentRoom(currentRoom),
        currentFood(currentFood),
        startRoom(startRoom),
        visitMap(visitMap),
        currentRoomResources(currentRoomResources) {
    }
};

}
