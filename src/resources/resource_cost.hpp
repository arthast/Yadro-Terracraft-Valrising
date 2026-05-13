#pragma once

#include "resource.hpp"

namespace terracraft::resource {
class ResourceCost {
private:
    ResourceType targetResource;

public:
    explicit ResourceCost(ResourceType targetResource) : targetResource(targetResource) {}

    int quantity(ResourceType type) const {
        int value = 0;
        switch (type) {
            case ResourceType::IRON:
                value = 7;
                break;
            case ResourceType::GOLD:
                value = 11;
                break;
            case ResourceType::GEMS:
                value = 23;
                break;
            case ResourceType::EXP:
                value = 1;
                break;
            default:
                return 0;
        }
        return type == targetResource ? value * 2 : value;
    }
};
}
