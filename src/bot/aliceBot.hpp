#pragma once

#include "BaseBot.hpp"
#include "../simulation/actions.hpp"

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

public:
    AliceBot(int food);

    actions::Action decide(const BotView& view) override;
};
}