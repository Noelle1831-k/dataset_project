#include "app.hpp"

using namespace std;

int mean_rev(Store &st) {
    vector<int> values = revision_values(st);
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / static_cast<int>(values.size());
}

int median_rev(Store &st) {
    vector<int> values = revision_values(st);
    if (values.empty()) {
        return 0;
    }
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

string dominant_tag(Store &st) {
    map<string, int> counts = tag_counts(st);
    string best_tag = "-";
    int best_count = 0;
    for (map<string, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > best_count) {
            best_tag = it->first;
            best_count = it->second;
        }
    }
    return best_tag;
}

int total_revs(Store &st) {
    int total = 0;
    for (map<string, Note>::iterator it = st.notes.begin(); it != st.notes.end(); ++it) {
        total += it->second.rev;
    }
    return total;
}

vector<string> cmd_stats(Store &st, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 0) {
        out.push_back("ERR ARG");
        return out;
    }
    out.push_back("STATS notes " + to_string(st.live_count()));
    out.push_back("STATS revs " + to_string(total_revs(st)));
    out.push_back("STATS meanrev " + to_string(mean_rev(st)));
    out.push_back("STATS medrev " + to_string(median_rev(st)));
    out.push_back("STATS tag " + dominant_tag(st));
    out.push_back("STATS devices " + to_string(st.devices.size()));
    out.push_back("STATS synced " + to_string(st.counters["synced"]));
    out.push_back("STATS END");
    return out;
}
