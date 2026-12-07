#include "common.hpp"
using namespace std;
using namespace engine;

vector<const Racer *> engine::filter_racers(const vector<const Racer *> &racers,
                                             const string &craft,
                                             const string &status) {
    vector<const Racer *> selected;
    for (const Racer *racer : racers) {
        if (!craft.empty() && racer->craft != craft) {
            continue;
        }
        if (!status.empty() && racer->status != status) {
            continue;
        }
        selected.push_back(racer);
    }
    return selected;
}

vector<const Racer *> engine::rank_racers(vector<const Racer *> racers, i64 limit) {
    sort(racers.begin(), racers.end(), [](const Racer *left, const Racer *right) {
        if (left->distance != right->distance) {
            return left->distance > right->distance;
        }
        if (left->best_gain != right->best_gain) {
            return left->best_gain > right->best_gain;
        }
        if (left->runs != right->runs) {
            return left->runs < right->runs;
        }
        return left->id < right->id;
    });
    if (static_cast<i64>(racers.size()) > limit) {
        racers.resize(static_cast<size_t>(limit));
    }
    return racers;
}

string engine::render_racer(const Racer &racer) {
    return "RACER id=" + racer.id + " craft=" + racer.craft +
           " status=" + racer.status + " distance=" + to_string(racer.distance) +
           " energy=" + to_string(racer.energy) +
           " accel=" + to_string(racer.accel) +
           " handling=" + to_string(racer.handling);
}
