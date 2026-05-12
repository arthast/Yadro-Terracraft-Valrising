#pragma once

#include "actions.hpp"
#include "game_stats.hpp"
#include "../map/dungeon.hpp"
#include "../map/visit_map.hpp"
#include "../resources/resource.hpp"
#include "../bot/BaseBot.hpp"

namespace terracraft::simulation {
class Simulation {
private:
    const map::Dungeon &dungeon;
    GameStats game_stats;
    map::VisitMap visit_map;
    bot::BaseBot& bot;
    // io

    void applyAction(const Action &action);



public:
    Simulation(
        const dungeon::Dungeon &dungeon,
        int startFood, bot::BaseBot& bot,
        resource::ResourceType targetResource
        );

    void run();
};
}