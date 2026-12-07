#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> &report_keys() {
    static const vector<string> keys = {"bucket"};
    return keys;
}

const vector<string> &bucket_modes() {
    static const vector<string> modes = {"descriptor", "key"};
    return modes;
}

}  // namespace

i64 mean_of(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    if (values.empty()) {
        return 0;
    }
    return total / static_cast<i64>(values.size());
}

i64 median_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 spread_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 low = values.front();
    i64 high = values.front();
    for (i64 value : values) {
        low = std::min(low, value);
        high = std::max(high, value);
    }
    return high - low;
}

vector<string> bucket_report(const Registry &registry, const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, report_keys())) {
        return {"ERR SYNTAX"};
    }
    TokenField mode = read_token(args, "bucket", bucket_modes(), false);
    if (!mode.ok) {
        return {"ERR ARG"};
    }
    string chosen = has_key(args, "bucket") ? mode.value : "descriptor";
    map<string, vector<i64>> groups;
    vector<i64> all_scores;
    for (const Track &track : registry.sorted_tracks()) {
        Profile profile = compute_profile(track);
        string name = chosen == "key" ? track.key : descriptor_name(profile.descriptor);
        groups[name].push_back(profile.score);
        all_scores.push_back(profile.score);
    }
    vector<string> lines;
    for (const auto &group : groups) {
        ostringstream line;
        line << "BUCKET " << group.first << " count=" << group.second.size()
             << " mean=" << mean_of(group.second);
        lines.push_back(line.str());
    }
    ostringstream total;
    total << "TOTAL " << all_scores.size() << " mean=" << mean_of(all_scores)
          << " median=" << median_of(all_scores);
    lines.push_back(total.str());
    ostringstream tail;
    tail << "OK REPORT buckets=" << groups.size();
    lines.push_back(tail.str());
    return lines;
}

string render_profile(const Profile &profile) {
    ostringstream line;
    line << "PROFILE descriptor=" << descriptor_name(profile.descriptor)
         << " energy=" << profile.energy << " calmness=" << profile.calmness
         << " happiness=" << profile.happiness << " valence=" << profile.valence
         << " score=" << profile.score;
    return line.str();
}

}  // namespace engine
