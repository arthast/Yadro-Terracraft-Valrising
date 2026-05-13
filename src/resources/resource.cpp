#include "resource.hpp"

#include <stdexcept>

namespace terracraft::resource {
std::size_t Resources::index(ResourceType type) {
    switch (type) {
        case ResourceType::IRON:
        case ResourceType::GOLD:
        case ResourceType::GEMS:
        case ResourceType::EXP:
            return static_cast<std::size_t>(type);
        default:
            throw std::invalid_argument("Unknown resource type");
    }
}

std::string resourceTypeToString(ResourceType type) {
    switch (type) {
        case ResourceType::IRON:
            return "iron";
        case ResourceType::GOLD:
            return "gold";
        case ResourceType::GEMS:
            return "gems";
        case ResourceType::EXP:
            return "exp";
        default:
            throw std::invalid_argument("Unknown resource type");
    }
}

ResourceType stringToResourceType(std::string_view resource) {
    if (resource == "iron") return ResourceType::IRON;
    if (resource == "gold") return ResourceType::GOLD;
    if (resource == "gems") return ResourceType::GEMS;
    if (resource == "exp") return ResourceType::EXP;

    return ResourceType::UNKNOWN;
}

int Resources::quantity(ResourceType type) const {
    return quantity_[index(type)];
}

bool Resources::empty(ResourceType type) const {
    return quantity(type) == 0;
}

void Resources::set(ResourceType type, int quantity) {
    quantity_[index(type)] = quantity;
}

int Resources::collectAll(ResourceType type) {
    int collected = quantity_[index(type)];
    set(type, 0);
    return collected;
}
}
