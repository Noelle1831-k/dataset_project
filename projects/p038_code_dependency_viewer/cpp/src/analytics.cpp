#include "app.hpp"

using namespace std;

string stats_line(const Store &st) {
    long long m = (long long)st.mods.size();
    long long e = (long long)st.edges.size();
    long long mods = 0;
    long long classes = 0;
    long long total = 0;
    long long mx = 0;
    long long isolated = 0;
    vector<string> ids = sorted_ids(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Module *v = get_module(st, ids[i]);
        if (v == NULL) {
            continue;
        }
        if (v->kind == "MOD") {
            mods += 1;
        } else {
            classes += 1;
        }
        total += v->lines;
        if (v->lines > mx) {
            mx = v->lines;
        }
        pair<int, int> deg = degrees(st, ids[i]);
        if (deg.first == 0 && deg.second == 0) {
            isolated += 1;
        }
    }
    long long mean = 0;
    if (m > 0) {
        mean = total / m;
    }
    return "STATS modules=" + to_string(m) + " edges=" + to_string(e)
        + " mod=" + to_string(mods) + " class=" + to_string(classes)
        + " lines=" + to_string(total) + " mean=" + to_string(mean)
        + " max=" + to_string(mx) + " isolated=" + to_string(isolated);
}

string impact_line(const Store &st, const string &mid) {
    vector<string> ids = impact_set(st, mid);
    string text = "IMPACT " + to_string(ids.size());
    for (size_t i = 0; i < ids.size(); i += 1) {
        text += " " + ids[i];
    }
    return text;
}

vector<string> list_lines(const Store &st, const string &kind) {
    vector<Module> rows = list_mods(st, kind);
    vector<string> out;
    out.push_back("LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Module &m = rows[i];
        pair<int, int> deg = degrees(st, m.id);
        out.push_back(m.id + " " + m.name + " " + m.kind + " " + to_string(m.lines)
                      + " " + to_string(deg.first) + " " + to_string(deg.second));
    }
    return out;
}
