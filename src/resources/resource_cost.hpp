#pragma once

#include <string_view>
#include <array>

namespace terracraft::resource {
class ResourceCost {
private:


public:
    int quantity(ResourceType type) const;

    bool empty(ResourceType type) const;

    void set(ResourceType type, int quantity);

    int collectAll(ResourceType type);
};
}
