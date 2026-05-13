#pragma once

#include "../map/visit_map.hpp"

#include <vector>

namespace terracraft::bot {

enum class PathMode {
    KNOWN,
    VISITED
};

class BasePath {
public:
    virtual ~BasePath() = default;

    virtual std::vector<int> buildRoute(
        int from,
        int to,
        const map::VisitMap& visited,
        PathMode mode = PathMode::KNOWN
    ) const = 0;
};

class BfsPath : public BasePath {
public:
    std::vector<int> buildRoute(
        int from,
        int to,
        const map::VisitMap& visited,
        PathMode mode = PathMode::KNOWN
    ) const override;
};

}
