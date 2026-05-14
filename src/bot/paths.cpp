#include "paths.hpp"

#include <algorithm>
#include <queue>

namespace terracraft::bot {
namespace {
    bool canUseRoom(int room, const map::VisitMap &visited, PathMode mode) {
        if (room < 0 || room >= visited.roomCount()) {
            return false;
        }
    if (!visited.isKnown(room)) {
        return false;
    }
    // В режиме VISITED путь строится только по уже посещенным комнатам.
    return mode != PathMode::VISITED || visited.isVisited(room);
}

    std::vector<int> restoreRoute(int from, int to, const std::vector<int> &previous) {
        std::vector<int> route;
        for (int room = to; room != from; room = previous[room]) {
            if (room < 0) {
                return {};
            }
            route.push_back(room);
        }
        std::reverse(route.begin(), route.end());
        return route;
    }
}

std::vector<int> BfsPath::buildRoute(
    int from,
    int to,
    const map::VisitMap &visited,
    PathMode mode
) const {
    if (from == to) {
        return {};
    }
    if (!canUseRoom(from, visited, mode) || !canUseRoom(to, visited, mode)) {
        return {};
    }

    std::vector<bool> used(static_cast<std::size_t>(visited.roomCount()), false);
    std::vector<int> previous(static_cast<std::size_t>(visited.roomCount()), -1);
    std::queue<int> queue;

    used[static_cast<std::size_t>(from)] = true;
    queue.push(from);

    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();

        auto neighbours = visited.getNeighbours(current);

        for (int next: neighbours) {
            if (!canUseRoom(next, visited, mode)) {
                continue;
            }
            auto nextIndex = static_cast<std::size_t>(next);
            if (used[nextIndex]) {
                continue;
            }

            used[nextIndex] = true;
            previous[nextIndex] = current;

            if (next == to) {
                return restoreRoute(from, to, previous);
            }

            queue.push(next);
        }
    }

    return {};
}
}
