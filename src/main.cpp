#include "bot/alice_bot.hpp"
#include "io/input.hpp"
#include "io/result_writer.hpp"
#include "simulation/simulation.hpp"

#include <exception>
#include <string>

int main(int argc, char *argv[]) {
    const std::string inputFile = argc > 1 ? argv[1] : "in.txt";

    try {
        terracraft::io::InputParser parser;
        terracraft::io::InputData input = parser.parseInput(inputFile);

        terracraft::bot::AliceBot bot(input.food, input.targetResource);
        terracraft::simulation::Simulation simulation(
            input.dungeon,
            input.food,
            bot,
            input.targetResource
        );
        simulation.run();
    } catch (const terracraft::io::ValidationError &error) {
        terracraft::io::ResultWriter writer;
        writer.writeInvalidLine(error.line());
        return 1;
    } catch (const std::exception &) {
        return 1;
    }

    return 0;
}
