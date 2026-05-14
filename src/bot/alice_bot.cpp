#include "alice_bot.hpp"

#include "../map/visit_map.hpp"

#include <algorithm>
#include <queue>
#include <utility>

namespace terracraft::bot {
namespace {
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

AliceBot::AliceBot(int food, resource::ResourceType targetResource)
    : foodLimitExplore(food / 2), costs_(targetResource) {
}

simulation::Action AliceBot::decide(const simulation::BotView &view) {
    if (phase_ == Phase::EXPLORE) {
        return decideExplore(view);
    }

    return decideReturn(view);
}

simulation::Action AliceBot::decideExplore(const simulation::BotView &view) {
    resource::ResourceType bestResource = chooseBestResource(view);
    // В фазе исследования берем один лучший ресурс в новой комнате.
    if (
        bestResource != resource::ResourceType::UNKNOWN &&
        collectedInExploreRooms.find(view.currentRoom) == collectedInExploreRooms.end()
    ) {
        collectedInExploreRooms.insert(view.currentRoom);
        return simulation::Action(bestResource);
    }

    if (foodSpentExplore >= foodLimitExplore) {
        phase_ = Phase::RETURN;
        return decideReturn(view);
    }

    // Одним BFS ищем ближайшую непосещенную комнату.
    std::vector<int> route = routeToNearestUnvisited(view);
    if (route.empty()) {
        phase_ = Phase::RETURN;
        return decideReturn(view);
    }

    ++foodSpentExplore;
    return simulation::Action(route.front());
}

simulation::Action AliceBot::decideReturn(const simulation::BotView &view) {
    phase_ = Phase::RETURN;

    if (view.currentRoom == view.startRoom) {
        return {};
    }

    // Возврат идет кратчайшим путем по посещенным комнатам.
    std::vector<int> route = pathBuilder.buildRoute(
        view.currentRoom,
        view.startRoom,
        view.visitMap,
        PathMode::VISITED
    );
    if (route.empty()) {
        return {};
    }

    if (view.currentFood > static_cast<int>(route.size())) {
        resource::ResourceType bestResource = chooseBestResourceOnReturn(view);
        if (bestResource != resource::ResourceType::UNKNOWN) {
            return simulation::Action(bestResource);
        }
    }

    return simulation::Action(route.front());
}

std::vector<int> AliceBot::routeToNearestUnvisited(const simulation::BotView &view) const {
    const auto &visited = view.visitMap;

    std::vector<bool> used(static_cast<std::size_t>(visited.roomCount()), false);
    std::vector<int> previous(static_cast<std::size_t>(visited.roomCount()), -1);
    std::vector<int> distance(static_cast<std::size_t>(visited.roomCount()), -1);
    std::queue<int> queue;

    int bestTarget = -1;
    int bestDistance = -1;

    used[static_cast<std::size_t>(view.currentRoom)] = true;
    distance[static_cast<std::size_t>(view.currentRoom)] = 0;
    queue.push(view.currentRoom);

    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();

        for (int next: visited.getNeighbours(current)) {
            if (!visited.isKnown(next)) {
                continue;
            }

            auto nextIndex = static_cast<std::size_t>(next);
            if (used[nextIndex]) {
                continue;
            }

            used[nextIndex] = true;
            previous[nextIndex] = current;
            distance[nextIndex] = distance[static_cast<std::size_t>(current)] + 1;

            // При равной дистанции выбираем комнату с меньшим номером.
            if (!visited.isVisited(next)) {
                if (
                    bestTarget == -1 ||
                    distance[nextIndex] < bestDistance ||
                    (distance[nextIndex] == bestDistance && next < bestTarget)
                ) {
                    bestTarget = next;
                    bestDistance = distance[nextIndex];
                }
            }

            queue.push(next);
        }
    }

    if (bestTarget == -1) {
        return {};
    }

    return restoreRoute(view.currentRoom, bestTarget, previous);
}

resource::ResourceType AliceBot::chooseBestResource(const simulation::BotView &view) const {
    resource::ResourceType bestType = resource::ResourceType::UNKNOWN;
    int bestCost = -1;

    for (resource::ResourceType type: resource::RESOURCE_TYPES) {
        if (view.currentRoomResources.quantity(type) <= 0) {
            continue;
        }

        int cost = costs_.quantity(type);
        if (cost > bestCost) {
            bestCost = cost;
            bestType = type;
        }
    }

    return bestType;
}

resource::ResourceType AliceBot::chooseBestResourceOnReturn(const simulation::BotView &view) const {
    return chooseBestResource(view);
}
}
