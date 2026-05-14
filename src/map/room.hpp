#pragma once

#include "../resources/resource.hpp"

#include <cstddef>
#include <vector>

namespace terracraft::map {
class Room {
private:
    std::size_t num;
    resource::Resources resources;
    std::vector<int> neighbours;

public:
    Room();

    Room(std::size_t num, const resource::Resources &resources, const std::vector<int> &neighbours);

    std::size_t getNum() const;

    const resource::Resources &getResources() const;

    const std::vector<int> &getNeighbours() const;
};
}
