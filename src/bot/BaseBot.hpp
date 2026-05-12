#pragma once

#include <vector>

namespace terracraft::bot {
class BaseBot {
public:
    virtual ~IBotStrategy() = default;

    virtual simulation::Action decide(const BotView& view) = 0;
};
}
