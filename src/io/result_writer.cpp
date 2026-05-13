#include "result_writer.hpp"

#include <stdexcept>

namespace terracraft::io {
ResultWriter::ResultWriter(const std::string &fileName) : output(fileName) {
    if (!output.is_open()) {
        throw std::runtime_error("Can't open result file: " + fileName);
    }
}

void ResultWriter::writeGo(int room) {
    currentRoom = room;
    output << "go " << room << '\n';
}

void ResultWriter::writeCollect(resource::ResourceType type) {
    if (currentRoom >= 0) {
        // Собранный ресурс в state нужно показывать как "_".
        collectedMarkers.insert(CollectedMarker{currentRoom, type});
    }
    output << "collect " << resource::resourceTypeToString(type) << '\n';
}

void ResultWriter::writeState(int room, const resource::Resources &resources) {
    currentRoom = room;
    output << "state " << room;
    for (resource::ResourceType type : resource::RESOURCE_TYPES) {
        output << ' ';
        if (currentRoom >= 0 && collectedMarkers.contains(CollectedMarker{currentRoom, type})) {
            output << "_";
        } else {
            output << resources.quantity(type);
        }
    }
    output << '\n';
}

void ResultWriter::writeResult(const resource::Resources &collected, int totalCost) {
    output << "result";
    for (resource::ResourceType type : resource::RESOURCE_TYPES) {
        output << ' ' << collected.quantity(type);
    }
    output << ' ' << totalCost << '\n';
}

void ResultWriter::writeInvalidLine(const std::string &line) {
    output << line << '\n';
}
}
