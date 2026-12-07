#include "app.hpp"

using namespace std;

int rank_score(const Target &target) {
    return target.priority * 1000 + target.value * 2 - target.distance;
}

bool target_less(const Target &left, const Target &right) {
    int left_score = rank_score(left);
    int right_score = rank_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.value != right.value) {
        return left.value > right.value;
    }
    if (left.distance != right.distance) {
        return left.distance < right.distance;
    }
    return left.id < right.id;
}

vector<Target> rank_targets(vector<Target> targets, int limit) {
    sort(targets.begin(), targets.end(), target_less);
    if (static_cast<int>(targets.size()) > limit) {
        targets.resize(limit);
    }
    return targets;
}

string best_active_id(const State &state) {
    const Target *best = nullptr;
    for (const Target &target : state.targets) {
        if (target.status != ACTIVE) {
            continue;
        }
        if (best == nullptr || target_less(target, *best)) {
            best = &target;
        }
    }
    if (best == nullptr) {
        return "-";
    }
    return best->id;
}
