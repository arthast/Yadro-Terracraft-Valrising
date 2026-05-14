#pragma once

#include "../resources/resource.hpp"

#include <cstddef>
#include <fstream>
#include <functional>
#include <unordered_set>
#include <string>

namespace terracraft::io {
class ResultWriter {
private:
    struct CollectedMarker {
        int room;
        resource::ResourceType type;

        bool operator==(const CollectedMarker &other) const = default;
    };

    struct CollectedMarkerHash {
        std::size_t operator()(const CollectedMarker &marker) const {
            std::size_t roomHash = std::hash<int>{}(marker.room);
            std::size_t typeHash = std::hash<int>{}(static_cast<int>(marker.type));
            return roomHash ^ (typeHash << 1);
        }
    };

    std::ofstream output;
    int currentRoom = -1;
    std::unordered_set<CollectedMarker, CollectedMarkerHash> collectedMarkers;

public:
    explicit ResultWriter(const std::string &fileName = "result.txt");

    void writeGo(int room);

    void writeCollect(resource::ResourceType type);

    void writeState(int room, const resource::Resources &resources);

    void writeResult(const resource::Resources &collected, int totalCost);

    void writeInvalidLine(const std::string &line);
};
}
