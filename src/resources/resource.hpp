#pragma once

#include <string_view>
#include <string>
#include <array>

namespace terracraft::resource {
enum class ResourceType {
    IRON = 0,
    GOLD = 1,
    GEMS = 2,
    EXP = 3,
    UNKNOWN = -1
};

constexpr std::size_t RESOURCE_COUNT = 4;

std::string resourceTypeToString(ResourceType type);

ResourceType stringToResourceType(std::string_view type);

class Resources {
private:
    std::array<int, static_cast<std::size_t>(RESOURCE_COUNT)> quantity_{};

public:
    int quantity(ResourceType type) const;

    bool empty(ResourceType type) const;

    void set(ResourceType type, int quantity);

    int collectAll(ResourceType type);
};
}
