#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace search {

vector<Run *> filter_runs(const vector<Run *> &runs,
                          const function<bool(const Run *)> &predicate) {
    vector<Run *> result;
    for (Run *run : runs) {
        if (predicate(run)) {
            result.push_back(run);
        }
    }
    return result;
}

vector<Run *> by_status(const vector<Run *> &runs, const string &status) {
    return filter_runs(runs, [&status](const Run *run) {
        return run->status == status;
    });
}

vector<Run *> scan_range(const vector<Run *> &runs, int low_steps, int high_steps) {
    if (low_steps > high_steps) {
        return {};
    }
    return filter_runs(runs, [low_steps, high_steps](const Run *run) {
        return run->steps >= low_steps && run->steps <= high_steps;
    });
}

vector<pair<i64, Run *>> rank_runs(const vector<Run *> &runs, int limit) {
    vector<pair<i64, Run *>> scored;
    for (Run *run : runs) {
        scored.emplace_back(score_run(*run), run);
    }
    sort(scored.begin(), scored.end(), [](const pair<i64, Run *> &left,
                                          const pair<i64, Run *> &right) {
        if (left.first != right.first) {
            return left.first > right.first;
        }
        if (left.second->steps != right.second->steps) {
            return left.second->steps < right.second->steps;
        }
        return left.second->run_id < right.second->run_id;
    });
    if (limit <= 0 || scored.size() <= static_cast<size_t>(limit)) {
        return scored;
    }
    return vector<pair<i64, Run *>>(scored.begin(), scored.begin() + limit);
}

}  // namespace search
}  // namespace engine
