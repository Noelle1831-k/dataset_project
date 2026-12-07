#include "app.hpp"

std::vector<std::string> doStats(Engine &eng, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    int finished = 0;
    int sumBest = 0;
    int minBest = 0;
    int maxBest = 0;
    int nitroTotal = 0;
    std::string bestId = "-";
    int maxWins = 0;
    std::string leaderId = "-";
    for (std::size_t i = 0; i < eng.cars.size(); i += 1) {
        const Car &car = eng.cars[i];
        nitroTotal += car.nitro;
        int wins = car.wins;
        if (wins > maxWins) {
            maxWins = wins;
            leaderId = car.id;
        } else if (wins == maxWins && wins > 0) {
            if (car.id < leaderId) {
                leaderId = car.id;
            }
        }
        int best = car.best;
        if (best <= 0) {
            continue;
        }
        finished += 1;
        sumBest += best;
        if (finished == 1) {
            minBest = best;
            maxBest = best;
            bestId = car.id;
            continue;
        }
        if (best < minBest) {
            minBest = best;
            bestId = car.id;
        } else if (best == minBest && car.id < bestId) {
            bestId = car.id;
        }
        if (best > maxBest) {
            maxBest = best;
        }
    }
    int average = 0;
    int spread = 0;
    if (finished > 0) {
        average = sumBest / finished;
        spread = maxBest - minBest;
    }
    std::string line = "STATS CARS=" + std::to_string(eng.cars.size()) +
                       " RACES=" + std::to_string(eng.racesDone) +
                       " FINISHED=" + std::to_string(finished) +
                       " BEST=" + bestId + " BESTTIME=" + std::to_string(minBest) +
                       " AVG=" + std::to_string(average) +
                       " SPREAD=" + std::to_string(spread) +
                       " NITRO=" + std::to_string(nitroTotal) +
                       " LEADER=" + leaderId;
    return {line};
}
