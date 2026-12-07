#include "common.hpp"

namespace engine {
using namespace std;

const vector<string> &metric_values() {
    static const vector<string> values = {"acc", "made", "volume"};
    return values;
}

Status parse_filters(const Args &args, Filters &out) {
    Status status = check_keys(args, {"type", "outcome", "min_dist", "max_dist"});
    if (status != Status::Ok) {
        return status;
    }
    Args::const_iterator it = args.find("type");
    if (it != args.end()) {
        status = decode_choice(it->second, shot_type_values(), out.type);
        if (status != Status::Ok) {
            return status;
        }
        out.has_type = true;
    }
    it = args.find("outcome");
    if (it != args.end()) {
        status = decode_choice(it->second, outcome_values(), out.outcome);
        if (status != Status::Ok) {
            return status;
        }
        out.has_outcome = true;
    }
    it = args.find("min_dist");
    if (it != args.end()) {
        status = decode_int(it->second, 0, 9999, out.min_dist);
        if (status != Status::Ok) {
            return status;
        }
    }
    it = args.find("max_dist");
    if (it != args.end()) {
        status = decode_int(it->second, 0, 9999, out.max_dist);
        if (status != Status::Ok) {
            return status;
        }
    }
    if (out.min_dist > out.max_dist) {
        return Status::Range;
    }
    return Status::Ok;
}

bool matches(const Shot &shot, const Filters &filters) {
    if (filters.has_type && shot.shot_type != filters.type) {
        return false;
    }
    if (filters.has_outcome && shot.outcome != filters.outcome) {
        return false;
    }
    if (shot.dist < filters.min_dist || shot.dist > filters.max_dist) {
        return false;
    }
    return true;
}

vector<Shot> select(const vector<Shot> &shots, const Filters &filters) {
    vector<Shot> found;
    for (size_t idx = 0; idx < shots.size(); ++idx) {
        if (matches(shots[idx], filters)) {
            found.push_back(shots[idx]);
        }
    }
    return found;
}

vector<Shot> sort_by_distance(const vector<Shot> &shots) {
    vector<Shot> ordered = shots;
    sort(ordered.begin(), ordered.end(), [](const Shot &left, const Shot &right) {
        if (left.dist != right.dist) {
            return left.dist < right.dist;
        }
        return left.shot_id < right.shot_id;
    });
    return ordered;
}

vector<Entry> rank_athletes(vector<Entry> entries, const string &metric) {
    sort(entries.begin(), entries.end(), [&metric](const Entry &left, const Entry &right) {
        if (metric == "acc") {
            if (left.acc_bps != right.acc_bps) {
                return left.acc_bps > right.acc_bps;
            }
            if (left.made != right.made) {
                return left.made > right.made;
            }
        } else if (metric == "made") {
            if (left.made != right.made) {
                return left.made > right.made;
            }
        } else if (left.attempts != right.attempts) {
            return left.attempts > right.attempts;
        }
        return left.athlete_id < right.athlete_id;
    });
    for (size_t idx = 0; idx < entries.size(); ++idx) {
        entries[idx].rank = static_cast<i64>(idx) + 1;
    }
    return entries;
}

}  // namespace engine
