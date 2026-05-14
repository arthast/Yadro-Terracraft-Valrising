#pragma once

#include <string_view>
#include <string>
#include <array>
#include <cstddef>

namespace terracraft::resource {
enum class ResourceType {
    IRON = 0,
    GOLD = 1,
    GEMS = 2,
    EXP = 3,
    UNKNOWN = -1
};

constexpr std::size_t RESOURCE_COUNT = 4;

inline constexpr std::array<ResourceType, RESOURCE_COUNT> RESOURCE_TYPES = {
    ResourceType::IRON,
    ResourceType::GOLD,
    ResourceType::GEMS,
    ResourceType::EXP
};

std::string resourceTypeToString(ResourceType type);

ResourceType stringToResourceType(std::string_view type);

class Resources {
private:
    std::array<int, static_cast<std::size_t>(RESOURCE_COUNT)> quantity_{};

    static std::size_t index(ResourceType type);

public:
    int quantity(ResourceType type) const;

    bool empty(ResourceType type) const;

    void set(ResourceType type, int quantity);

    int collectAll(ResourceType type);
};
}
