#include "common.hpp"
using namespace std;
using namespace engine;

vector<Artifact> engine::top_artifacts(const vector<Artifact> &finds, i64 min_value, i64 limit) {
    vector<Artifact> chosen;
    for (const Artifact &item : finds) {
        if (item.value >= min_value) { chosen.push_back(item); }
    }
    sort(chosen.begin(), chosen.end(), [](const Artifact &a, const Artifact &b) {
        if (a.value != b.value) { return a.value > b.value; }
        return a.id < b.id;
    });
    if (limit < static_cast<i64>(chosen.size())) { chosen.resize(static_cast<size_t>(limit)); }
    return chosen;
}

vector<RunRecord> engine::top_runs(const vector<RunRecord> &runs, i64 limit) {
    vector<RunRecord> chosen = runs;
    sort(chosen.begin(), chosen.end(), [](const RunRecord &a, const RunRecord &b) {
        if (a.score != b.score) { return a.score > b.score; }
        return a.run < b.run;
    });
    if (limit < static_cast<i64>(chosen.size())) { chosen.resize(static_cast<size_t>(limit)); }
    return chosen;
}

i64 engine::collected_count(const vector<Artifact> &finds) {
    i64 total = 0;
    for (const Artifact &item : finds) { if (item.collected) { total += 1; } }
    return total;
}
