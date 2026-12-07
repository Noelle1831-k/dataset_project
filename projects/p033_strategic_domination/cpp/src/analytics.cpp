#include "app.hpp"

struct Aggregate {
    int owned = 0;
    int enemy = 0;
    int troops = 0;
    int forts = 0;
    int average = 0;
};

static Aggregate collectStats(const GameState &state) {
    Aggregate summary;
    int scoreSum = 0;
    for (const Province &province : state.provinces) {
        if (province.owner == 'P') {
            summary.owned += 1;
        } else {
            summary.enemy += 1;
        }
        summary.troops += province.garrison;
        summary.forts += province.fort;
        scoreSum += provinceScore(province);
    }
    summary.average = state.n > 0 ? scoreSum / state.n : 0;
    return summary;
}

std::string statsCommand(const GameState &state) {
    if (state.n <= 0) {
        return "ERR STATE";
    }
    Aggregate summary = collectStats(state);
    std::ostringstream output;
    output << "STATS " << state.turns << " " << state.gold << " "
           << state.manpower << " " << summary.owned << " " << summary.enemy
           << " " << summary.troops << " " << summary.forts << " "
           << summary.average;
    return output.str();
}
