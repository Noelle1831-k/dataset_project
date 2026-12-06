#include "app.hpp"

namespace city {
namespace query {

std::string racerLine(const Racer &racer) {
    int status = racer.finished ? 1 : 0;
    std::string line = "RACER " + std::to_string(racer.rid) + " " + racer.name + " " +
        std::to_string(racer.progress) + " " + std::to_string(racer.stamina) + " " +
        std::to_string(status) + " " + std::to_string(racer.finish_tick);
    return line;
}

void printRacer(const Racer &racer) {
    std::cout << racerLine(racer) << std::endl;
}

Racer *queryOne(RaceState &state, int rid) {
    return store::findRacer(state, rid);
}

std::vector<Racer> matchingRacers(const RaceState &state, int minimum) {
    std::vector<Racer> selected;
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        if (state.racers[index].progress >= minimum) {
            selected.push_back(state.racers[index]);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Racer &left, const Racer &right) {
        return left.rid < right.rid;
    });
    return selected;
}

int queryAll(const RaceState &state, int minimum) {
    std::vector<Racer> selected = matchingRacers(state, minimum);
    std::cout << "COUNT " << selected.size() << std::endl;
    for (std::size_t index = 0; index < selected.size(); index += 1) {
        printRacer(selected[index]);
    }
    return static_cast<int>(selected.size());
}

}
}
