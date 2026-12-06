#include "app.hpp"

void snapshot(State &state) {
    if (state.snapshots.size() >= 50) {
        state.snapshots.erase(state.snapshots.begin());
    }
    Snapshot saved;
    saved.series = state.series;
    saved.anomalies = state.anomalies;
    saved.next_anomaly = state.next_anomaly;
    state.snapshots.push_back(saved);
}

std::string undo(State &state) {
    if (state.snapshots.empty()) {
        return "ERR STATE";
    }
    Snapshot saved = state.snapshots.back();
    state.snapshots.pop_back();
    state.series = saved.series;
    state.anomalies = saved.anomalies;
    state.next_anomaly = saved.next_anomaly;
    return "OK UNDO";
}
