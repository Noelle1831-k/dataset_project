#include "app.hpp"

namespace city {
namespace analytics {

int averageProgress(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

void printStats(const RaceState &state) {
    int count = static_cast<int>(state.racers.size());
    int total = 0;
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        total += state.racers[index].progress;
    }
    int average = averageProgress(total, count);
    int finished = ranking::finishedCount(state);
    int best = ranking::bestProgress(state);
    int leader = ranking::leaderId(state);
    std::cout << "STATS racers=" << count << " total=" << total << " avg=" << average
              << " finished=" << finished << " leader=";
    if (leader < 0) {
        std::cout << "-";
    } else {
        std::cout << leader;
    }
    std::cout << " best=" << best << std::endl;
}

}
}
