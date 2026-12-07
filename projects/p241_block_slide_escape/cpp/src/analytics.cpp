#include "app.hpp"

using namespace std;

int completed_actions(const State &state)
{
    int total = 0;
    for (const Record &record : state.records) {
        total += record.actions;
    }
    return total;
}

int mean_actions(const State &state)
{
    int count = static_cast<int>(state.records.size());
    if (count == 0) {
        return 0;
    }
    return completed_actions(state) / count;
}

int best_actions(const State &state)
{
    if (state.records.empty()) {
        return 0;
    }
    int best = state.records[0].actions;
    for (const Record &record : state.records) {
        if (record.actions < best) {
            best = record.actions;
        }
    }
    return best;
}

string stats_line(const State &state)
{
    return "STATS runs=" + to_string(state.stats.runs) +
        " escaped=" + to_string(state.stats.escaped) +
        " moves=" + to_string(state.stats.moves) +
        " slides=" + to_string(state.stats.slides) +
        " undos=" + to_string(state.stats.undos) +
        " failed=" + to_string(state.stats.failed) +
        " records=" + to_string(state.records.size()) +
        " avg_actions=" + to_string(mean_actions(state)) +
        " best_actions=" + to_string(best_actions(state));
}
