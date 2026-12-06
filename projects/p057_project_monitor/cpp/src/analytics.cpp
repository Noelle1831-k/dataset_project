#include "app.hpp"

namespace pm {

int averageProgress(const State &state) {
    int count = state.liveCount();
    if (count == 0) {
        return 0;
    }
    return progressTotal(state) / count;
}

std::string statsLine(const State &state) {
    int active = 0;
    int done = 0;
    int late = 0;
    statusCounts(state, active, done, late);
    std::string line = "STATS projects=" + std::to_string(state.liveCount());
    line += " active=" + std::to_string(active);
    line += " done=" + std::to_string(done);
    line += " late=" + std::to_string(late);
    line += " avg_progress=" + std::to_string(averageProgress(state));
    line += " total_spent=" + std::to_string(spentTotal(state));
    line += " budget_left=" + std::to_string(budgetLeft(state));
    return line;
}

}
