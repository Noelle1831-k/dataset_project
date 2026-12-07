#include "common.hpp"

using namespace std;
using namespace engine;

static i64 medianValue(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t n = values.size();
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

static i64 percentile90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const i64 n = static_cast<i64>(values.size());
    const i64 index = ((90 * n + 99) / 100) - 1;
    return values[static_cast<size_t>(index)];
}

string engine::formatRow(const Module &module) {
    return "ROW id=" + module.id + " lang=" + module.lang +
           " loc=" + to_string(module.loc) +
           " comments=" + to_string(module.comments) +
           " blanks=" + to_string(module.blanks) +
           " deps=" + to_string(module.deps) +
           " total=" + to_string(module.total()) +
           " density=" + to_string(module.density());
}

vector<string> engine::reportLines(const vector<Module> &modules) {
    i64 loc_total = 0;
    i64 comments = 0;
    i64 blanks = 0;
    for (const Module &module : modules) {
        loc_total += module.loc;
        comments += module.comments;
        blanks += module.blanks;
    }
    const i64 all_total = loc_total + comments + blanks;
    const i64 density = all_total > 0 ? (loc_total * 10000) / all_total : 0;
    i64 counts[4] = {0, 0, 0, 0};
    vector<i64> locs;
    vector<i64> deps;
    locs.reserve(modules.size());
    deps.reserve(modules.size());
    for (const Module &module : modules) {
        counts[static_cast<int>(module.size())] += 1;
        locs.push_back(module.loc);
        deps.push_back(module.deps);
    }
    vector<string> lines;
    lines.push_back("SUMMARY modules=" + to_string(modules.size()) +
                    " loc=" + to_string(loc_total) +
                    " total=" + to_string(all_total) +
                    " density=" + to_string(density));
    lines.push_back("TYPES EMPTY=" + to_string(counts[0]) +
                    " SMALL=" + to_string(counts[1]) +
                    " MEDIUM=" + to_string(counts[2]) +
                    " LARGE=" + to_string(counts[3]));
    lines.push_back("MEDIAN loc=" + to_string(medianValue(locs)) +
                    " deps=" + to_string(medianValue(deps)));
    lines.push_back("P90 loc=" + to_string(percentile90(locs)) +
                    " deps=" + to_string(percentile90(deps)));
    if (modules.empty()) {
        lines.push_back("TOP none");
        return lines;
    }
    const Module *top = &modules.front();
    for (const Module &module : modules) {
        if (module.loc > top->loc ||
            (module.loc == top->loc && module.id < top->id)) {
            top = &module;
        }
    }
    lines.push_back("TOP id=" + top->id + " loc=" + to_string(top->loc) +
                    " total=" + to_string(top->total()));
    return lines;
}
