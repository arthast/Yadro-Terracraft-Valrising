#pragma once

#include <exception>
#include <string>
#include <string_view>
#include <vector>

#include "../map/dungeon.hpp"
#include "../map/room.hpp"
#include "../resources/resource.hpp"

namespace terracraft::io {
class ValidationError : public std::exception {
private:
    std::string error;

public:
    explicit ValidationError(std::string error);

    const char *what() const noexcept override;

    const std::string &line() const;
};

struct InputData {
    map::Dungeon dungeon;
    int food;
    resource::ResourceType targetResource;
};

class InputParser {
private:
    map::Room parseRoom(
        const std::string &line,
        int lastRoom
    ) const;

    std::vector<int> parseNeighbours(
        const std::string &value,
        const std::string &line,
        int lastRoom
    ) const;

    resource::Resources parseResources(
        const std::vector<std::string> &tokens,
        const std::string &line
    ) const;

    int parseInteger(
        const std::string &value,
        int minValue,
        int maxValue,
        const std::string &line
    ) const;

public:
    InputData parseInput(const std::string &file_name) const;
};
}
