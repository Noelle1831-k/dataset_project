#include "app.hpp"

namespace {

long long empireScore(const Game &game) {
    long long techSum = 0;
    for (int tid = 1; tid <= 3; ++tid) {
        techSum += game.tech[tid];
    }
    return game.credits + static_cast<long long>(game.colonies.size()) * 100 +
           totalPop(game) * 10 + techSum * 50 + totalPower(game) * 20;
}

int peakPower(const Game &game) {
    int best = 0;
    for (size_t i = 0; i < game.ships.size(); ++i) {
        int value = shipPower(game, game.ships[i]);
        if (value > best) {
            best = value;
        }
    }
    return best;
}

}  // namespace

string statsLine(const Game &game) {
    if (!game.ready) {
        return "ERR STATE";
    }
    long long techSum = 0;
    for (int tid = 1; tid <= 3; ++tid) {
        techSum += game.tech[tid];
    }
    return "STATS tick=" + to_string(game.tick) + " credits=" + to_string(game.credits) +
           " fuel=" + to_string(game.fuel) + " ships=" + to_string(game.ships.size()) +
           " colonies=" + to_string(game.colonies.size()) + " pop=" + to_string(totalPop(game)) +
           " income=" + to_string(totalIncome(game)) + " tech=" + to_string(techSum) +
           " power=" + to_string(peakPower(game)) + " score=" + to_string(empireScore(game));
}
