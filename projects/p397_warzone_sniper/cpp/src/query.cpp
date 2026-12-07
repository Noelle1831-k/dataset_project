#include "app.hpp"

using namespace std;

vector<string> command_query(const vector<string> &args, const State &state) {
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    int limit = 0;
    int max_distance = 0;
    int min_priority = 0;
    if (!parse_integer(args[0], limit) || !parse_integer(args[1], max_distance) ||
        !parse_integer(args[2], min_priority)) {
        return {"ERR ARGS"};
    }
    if (!within(limit, 1, 64) || !within(max_distance, 1, 1500)) {
        return {"ERR RANGE"};
    }
    if (!within(min_priority, 1, 100)) {
        return {"ERR RANGE"};
    }
    vector<Target> candidates;
    for (const Target &target : state.targets) {
        if (target.status != ACTIVE) {
            continue;
        }
        if (target.distance > max_distance) {
            continue;
        }
        if (target.priority < min_priority) {
            continue;
        }
        candidates.push_back(target);
    }
    vector<Target> selected = rank_targets(candidates, limit);
    vector<string> lines;
    lines.push_back("RESULT " + to_string(selected.size()));
    for (size_t index = 0; index < selected.size(); index += 1) {
        string line = "RANK " + to_string(index + 1) + " ";
        line += selected[index].id + " " + to_string(rank_score(selected[index]));
        lines.push_back(line);
    }
    return lines;
}
