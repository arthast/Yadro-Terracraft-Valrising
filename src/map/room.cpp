#include "../resources/resource.hpp"
#include "room.hpp"

namespace terracraft::map {
Room::Room(size_t num, const resource::Resources &resources, const std::vector<int> &neighbours)
    : num(num), resources(resources), neighbours(neighbours) {
}

size_t Room::num() const {
    return num;
}

const resource::Resources &Room::getResources() const {
    return resources;
}

const std::vector<int> &Room::getNeighbours() const {
    return neighbours;
}
}
