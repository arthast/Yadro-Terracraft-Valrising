#pragma once

#include "../resources/resource.hpp"

#include <vector>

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

}
