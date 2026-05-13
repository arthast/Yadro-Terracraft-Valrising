#pragma once

#include "actions.hpp"
#include "game_stats.hpp"
#include "../map/dungeon.hpp"
#include "../map/visit_map.hpp"
#include "../io/result_writer.hpp"
#include "../resources/resource.hpp"
#include "../resources/resource_cost.hpp"
#include "../bot/base_bot.hpp"

namespace terracraft::simulation {
class Simulation {
private:
    const map::Dungeon &dungeon;
    GameStats game_stats;
    map::VisitMap visit_map;
    bot::BaseBot &bot;
    resource::ResourceCost costs_;
    io::ResultWriter writer;

    void applyAction(const Action &action);

    BotView buildBotView() const;

    int totalCost() const;

    void writeStateIfNeeded();

public:
    Simulation(
        const map::Dungeon &dungeon,
        int startFood,
        bot::BaseBot &bot,
        resource::ResourceType targetResource
    );

    void run();
};
}
