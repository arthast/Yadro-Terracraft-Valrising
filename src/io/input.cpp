#include <fstream>
#include <stdexcept>
#include <sstream>
#include <algorithm>

#include "input.hpp"

namespace terracraft::io {
ValidationError::ValidationError(std::string error) : error(std::move(error)) {
}

const std::string &ValidationError::line() const {
    return error;
}

InputData parseInput(const std::string file_name) {
    std::ifstream ifs(file_name);

    if (!ifs.is_open()) {
        throw ValidationError("Could not open file: " + file_name);
    }

    std::string line;

    // Количество комнат
    if (!std::getline(ifs, line)) {
        throw ValidationError(line);
    }

    int N = parseInteger(line, 1, 255, line);

    // Вводим комнаты
    std::vector<map::Room> rooms(N + 1);
    for (int i = 0; i < N; i++) {
        if (!std::getline(ifs, line)) {
            throw ValidationError(line);
        }

        rooms[i] = parseRoom(line, i);
    }

    // Последняя строчка с едой
    if (!std::getline(input, line)) {
        throw ValidationError("");
    }

    std::vector<std::string> parts;
    std::istringstream ss(line);

    std::string token;
    while (ss >> token) {
        parts.push_back(token);
    }

    if (tokens.size() != 2) {
        throw ValidationError(line);
    }

    int food = parseInteger(tokens[0], 2, 255, line);

    resource::ResourceType targetResource = resource::stringToResourceType(tokens[1]);

    if (targetResource == resource::ResourceType::UNKNOWN) {
        throw ValidationError(line);
    }

    map::Dungeon dungeon(std::move(rooms));

    return InputData{
        std::move(dungeon),
        food,
        targetResource
    };
}

int InputParser::parseInteger(
    const std::string &value,
    int minValue,
    int maxValue,
    const std::string &line
) const {
    if (value.empty()) {
        throw ValidationError(line);
    }

    for (const char &ch: value) {
        if (!std::isdigit(ch)) {
            throw ValidationError(line);
        }
    }

    int number = 0;

    try {
        number = std::stoi(value);
    } catch (...) {
        throw ValidationError(line);
    }

    if (number < minValue || number > maxValue) {
        throw ValidationError(line);
    }

    return number;
}

std::vector<int> InputParser::parseNeighbours(const std::string &value, const std::string &line, int lastRoom) const {
    if (value.empty()) {
        throw ValidationError(line);
    }

    std::vector<int> neighbours;
    std::string cur;
    for (const char &ch: value) {
        if (ch == ',') {
            if (cur.empty()) {
                throw ValidationError(line);
            }

            int roomNum = parseInteger(cur, 0, lastRoom, line);
            neighbours.push_back(roomNum);
            cur = "";
        } else {
            cur += ch;
        }
    }

    if (cur.empty()) {
        throw ValidationError(line);
    }

    int roomNum = parseInteger(cur, 0, lastRoom, line);
    neighbours.push_back(roomNum);

    std::sort(neighbours.begin(), neighbours.end());

    for (int i = 0; i < static_cast<int>(neighbours.size()) - 1; i++) {
        if (neighbours[i] == neighbours[i + 1]) {
            throw ValidationError(line);
        }
    }
    return neighbours;
}

resource::Resources InputParser::parseResources(
    const std::vector<std::string> &tokens,
    const std::string &line
) const {
    resource::Resources resources;

    int iron = parseInteger(tokens[2], 0, 255, line);
    int gold = parseInteger(tokens[3], 0, 255, line);
    int gems = parseInteger(tokens[4], 0, 255, line);
    int exp = parseInteger(tokens[5], 0, 255, line);

    resources.set(resource::ResourceType::IRON, iron);
    resources.set(resource::ResourceType::GOLD, gold);
    resources.set(resource::ResourceType::GEMS, gems);
    resources.set(resource::ResourceType::EXP, exp);

    return resources;
}

map::Room InputParser::parseRoom(const std::string &line, int lastRoom) const {
    std::vector<std::string> parts;
    std::istringstream ss(line);

    std::string token;
    while (ss >> token) {
        parts.push_back(token);
    }

    if (parts.size() != 6) {
        throw ValidationError(line);
    }

    int roomNum = parseInteger(parts[0], 0, 255, line);

    std::vector<int> neighbours = parseNeighbours(parts[1], roomNum);

    resource::Resources resources = parseResources(parts, line);

    return map::Room(roomNum, resources, std::move(neighbours));
}
}
