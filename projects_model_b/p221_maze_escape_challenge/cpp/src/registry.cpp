#include "common.hpp"

using namespace std;
using namespace engine;

Run &Registry::create(int level, int budget) {
    Run run = create_run(next_id_, level, budget);
    int key = next_id_;
    next_id_ += 1;
    runs_[key] = run;
    return runs_[key];
}

Run *Registry::get(int run_id) {
    auto found = runs_.find(run_id);
    return found == runs_.end() ? nullptr : &found->second;
}

Run &Registry::require(int run_id) {
    Run *run = get(run_id);
    if (run == nullptr) {
        fail("NOT_FOUND");
    }
    return *run;
}

vector<Run *> Registry::all_runs() {
    vector<Run *> result;
    for (auto &entry : runs_) {
        result.push_back(&entry.second);
    }
    return result;
}

map<string, int> Registry::status_counts() const {
    map<string, int> counters;
    counters["ACTIVE"] = 0;
    counters["ESCAPED"] = 0;
    counters["EXHAUSTED"] = 0;
    for (const auto &entry : runs_) {
        counters[entry.second.status] += 1;
    }
    return counters;
}

vector<Run *> Registry::lookup_many(const vector<int> &run_ids) {
    vector<Run *> result;
    for (int run_id : run_ids) {
        Run *run = get(run_id);
        if (run != nullptr) {
            result.push_back(run);
        }
    }
    return result;
}

int Registry::count() const {
    return static_cast<int>(runs_.size());
}
