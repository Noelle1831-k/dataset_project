#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_record(Canvas &canvas) {
    vector<Placement> snapshot;
    snapshot.reserve(canvas.placements.size());
    for (const auto &entry : canvas.placements) {
        snapshot.push_back(entry.second);
    }
    canvas.history.push_back(std::move(snapshot));
}

int engine::jrn_rollback(Canvas &canvas, int steps) {
    if (steps == 0) {
        throw EngineError("ARG");
    }
    if (steps < 0 || static_cast<size_t>(steps) > canvas.history.size()) {
        throw EngineError("STATE");
    }
    size_t chosen_index = canvas.history.size() - static_cast<size_t>(steps);
    vector<Placement> chosen = canvas.history[chosen_index];
    canvas.placements.clear();
    for (const Placement &placement : chosen) {
        canvas.placements.emplace(placement.image_id, placement);
    }
    canvas.history.erase(canvas.history.begin() + static_cast<long>(chosen_index),
                         canvas.history.end());
    return static_cast<int>(canvas.placements.size());
}
