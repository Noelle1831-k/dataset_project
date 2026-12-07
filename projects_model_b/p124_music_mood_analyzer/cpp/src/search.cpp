#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> &filter_keys() {
    static const vector<string> keys = {"descriptor", "minScore", "maxScore", "key"};
    return keys;
}

const vector<string> &leaderboard_keys() {
    static const vector<string> keys = {"top", "metric"};
    return keys;
}

const vector<string> &metric_names() {
    static const vector<string> names = {"score", "energy", "calm"};
    return names;
}

i64 metric_value(const Profile &profile, const string &metric) {
    if (metric == "energy") {
        return profile.energy;
    }
    if (metric == "calm") {
        return profile.calmness;
    }
    return profile.score;
}

struct Row {
    Track track;
    Profile profile;
    i64 value = 0;
};

}  // namespace

vector<string> filter_tracks(const Registry &registry, const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, filter_keys())) {
        return {"ERR SYNTAX"};
    }
    TokenField descriptor = read_token(args, "descriptor", descriptor_names(), false);
    TokenField key = read_token(args, "key", key_names(), false);
    IntField min_score = read_int(args, "minScore", 0, 10000, false);
    IntField max_score = read_int(args, "maxScore", 0, 10000, false);
    if (!descriptor.ok || !key.ok || !min_score.ok || !max_score.ok) {
        return {"ERR ARG"};
    }
    bool has_descriptor = has_key(args, "descriptor");
    bool has_key_filter = has_key(args, "key");
    i64 low = has_key(args, "minScore") ? min_score.value : 0;
    i64 high = has_key(args, "maxScore") ? max_score.value : 10000;
    vector<string> lines;
    vector<pair<Track, Profile>> matches;
    for (const Track &track : registry.sorted_tracks()) {
        Profile profile = compute_profile(track);
        if (has_key_filter && track.key != key.value) {
            continue;
        }
        if (has_descriptor && descriptor_name(profile.descriptor) != descriptor.value) {
            continue;
        }
        if (profile.score < low || profile.score > high) {
            continue;
        }
        matches.push_back(make_pair(track, profile));
    }
    ostringstream head;
    head << "OK FILTER count=" << matches.size();
    lines.push_back(head.str());
    for (const auto &match : matches) {
        ostringstream line;
        line << "MATCH " << match.first.ident << " " << descriptor_name(match.second.descriptor)
             << " score=" << match.second.score;
        lines.push_back(line.str());
    }
    return lines;
}

vector<string> leaderboard(const Registry &registry, const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, leaderboard_keys())) {
        return {"ERR SYNTAX"};
    }
    IntField top = read_int(args, "top", 1, 32, false);
    TokenField metric = read_token(args, "metric", metric_names(), false);
    if (!top.ok || !metric.ok) {
        return {"ERR ARG"};
    }
    i64 limit = has_key(args, "top") ? top.value : 3;
    string chosen = has_key(args, "metric") ? metric.value : "score";
    vector<Row> rows;
    for (const Track &track : registry.sorted_tracks()) {
        Row row;
        row.track = track;
        row.profile = compute_profile(track);
        row.value = metric_value(row.profile, chosen);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const Row &left, const Row &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        if (left.profile.score != right.profile.score) {
            return left.profile.score > right.profile.score;
        }
        return left.track.ident < right.track.ident;
    });
    vector<string> lines;
    std::size_t returned = std::min(static_cast<std::size_t>(limit), rows.size());
    for (std::size_t i = 0; i < returned; i += 1) {
        const Row &row = rows[i];
        ostringstream line;
        line << "RANK " << (i + 1) << " " << row.track.ident;
        if (chosen == "score") {
            line << " score=" << row.value;
        } else {
            line << " " << chosen << "=" << row.value << " score=" << row.profile.score;
        }
        lines.push_back(line.str());
    }
    ostringstream tail;
    tail << "OK LEADERBOARD returned=" << returned << " total=" << rows.size();
    lines.push_back(tail.str());
    return lines;
}

}  // namespace engine
