#include "app.hpp"

using namespace std;

int median_distance(const vector<Target> &targets) {
    if (targets.empty()) {
        return 0;
    }
    vector<int> distances;
    for (const Target &target : targets) {
        distances.push_back(target.distance);
    }
    sort(distances.begin(), distances.end());
    size_t middle = distances.size() / 2;
    if (distances.size() % 2 == 1) {
        return distances[middle];
    }
    return (distances[middle - 1] + distances[middle]) / 2;
}

vector<string> command_stats(const vector<string> &args, const State &state) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    int total = static_cast<int>(state.targets.size());
    int sum_priority = 0;
    int sum_distance = 0;
    for (const Target &target : state.targets) {
        sum_priority += target.priority;
        sum_distance += target.distance;
    }
    int priority_mean = total > 0 ? sum_priority / total : 0;
    int distance_mean = total > 0 ? sum_distance / total : 0;
    string best = best_active_id(state);
    string summary = "STATS total=" + to_string(total);
    summary += " active=" + to_string(active_count(state));
    summary += " neutralized=" + to_string(neutralized_count(state));
    summary += " shots=" + to_string(state.shots);
    summary += " hits=" + to_string(state.hits);
    summary += " ammo=" + to_string(state.ammo);
    summary += " alert=" + to_string(state.alert);
    summary += " score=" + to_string(state.score);
    summary += " failed=" + to_string(state.failed);
    string aggregate = "AGG value_total=" + to_string(value_total(state));
    aggregate += " active_value=" + to_string(active_value(state));
    aggregate += " priority_mean=" + to_string(priority_mean);
    aggregate += " distance_mean=" + to_string(distance_mean);
    aggregate += " median_distance=" + to_string(median_distance(state.targets));
    aggregate += " top=" + best;
    return {summary, aggregate};
}
