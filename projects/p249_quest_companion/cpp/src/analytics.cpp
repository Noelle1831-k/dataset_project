#include "app.hpp"

namespace qc {

Stats aggregate(State &state) {
    Stats stats;
    stats.quests = 0;
    stats.open = 0;
    stats.done = 0;
    stats.objectives = 0;
    stats.doneObjectives = 0;
    stats.rewardTotal = 0;
    stats.progressAverage = 0;
    stats.categories = 0;
    long long progressSum = 0;
    for (Quest *quest : allQuests(state)) {
        stats.quests += 1;
        if (questStatus(*quest) == "DONE") {
            stats.done += 1;
        } else {
            stats.open += 1;
        }
        int done = 0;
        int total = 0;
        objectiveCounts(*quest, done, total);
        stats.objectives += total;
        stats.doneObjectives += done;
        stats.rewardTotal += quest->reward;
        progressSum += progressBp(*quest);
    }
    if (stats.quests > 0) {
        stats.progressAverage = static_cast<int>(progressSum / stats.quests);
    }
    stats.categories = static_cast<int>(categoryNames(state).size());
    return stats;
}

std::string statsLine(State &state) {
    Stats stats = aggregate(state);
    return "STATS quests=" + std::to_string(stats.quests) +
           " open=" + std::to_string(stats.open) +
           " done=" + std::to_string(stats.done) +
           " objs=" + std::to_string(stats.objectives) +
           " done_objs=" + std::to_string(stats.doneObjectives) +
           " reward_total=" + std::to_string(stats.rewardTotal) +
           " progress_avg=" + std::to_string(stats.progressAverage) +
           " categories=" + std::to_string(stats.categories);
}

}
