#pragma once

#include "../resources/resource.hpp"

#include <vector>

namespace terracraft::map {
class Room {
private:
    size_t num;
    resource::Resources resources;
    std::vector<int> neighbours;

public:
    Room(size_t num, const resource::Resources &resources, const std::vector<int> &neighbours);

    size_t getNum() const;

    const resource::Resources &getResources() const;

    const std::vector<int> &getNeighbours() const;
};
}
