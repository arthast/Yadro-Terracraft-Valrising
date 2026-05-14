#pragma once

#include "base_bot.hpp"
#include "paths.hpp"
#include "../simulation/actions.hpp"
#include "../resources/resource.hpp"
#include "../resources/resource_cost.hpp"

#include <unordered_set>
#include <vector>

namespace terracraft::bot {
class AliceBot : public BaseBot {
private:
    enum class Phase {
        EXPLORE,
        RETURN
    };

    Phase phase_ = Phase::EXPLORE;

    int foodLimitExplore;
    int foodSpentExplore = 0;
    BfsPath pathBuilder;
    resource::ResourceCost costs_;
    std::unordered_set<int> collectedInExploreRooms;

    simulation::Action decideExplore(const simulation::BotView& view);
    simulation::Action decideReturn(const simulation::BotView& view);

    std::vector<int> routeToNearestUnvisited(const simulation::BotView& view) const;
    resource::ResourceType chooseBestResource(const simulation::BotView& view) const;
    resource::ResourceType chooseBestResourceOnReturn(const simulation::BotView& view) const;

public:
    AliceBot(int food, resource::ResourceType targetResource);

    simulation::Action decide(const simulation::BotView& view) override;
};
}
