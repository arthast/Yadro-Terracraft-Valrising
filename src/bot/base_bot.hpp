#pragma once

#include "../simulation/actions.hpp"

namespace terracraft::bot {
class BaseBot {
public:
    virtual ~BaseBot() = default;

    virtual simulation::Action decide(const simulation::BotView& view) = 0;
};
}
