#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::parse_filter(const vector<string> &tokens, FilterSpec &spec, string &error) {
    map<string, string> pairs;
    set<string> allowed = {"player", "min", "max", "order", "limit"};
    Status status = split_pairs(tokens, allowed, pairs, error);
    if (status != Status::Ok) {
        return status;
    }
    spec = FilterSpec();
    for (const auto &entry : pairs) {
        if (entry.first == "order") {
            if (entry.second != "asc" && entry.second != "desc") {
                error = "ARG";
                return Status::BadArg;
            }
            spec.descending = entry.second == "desc";
            continue;
        }
        i64 number = 0;
        if (!decode_int(entry.second, number)) {
            error = "ARG";
            return Status::BadArg;
        }
        if (entry.first == "player") {
            spec.has_player = true;
            spec.player = static_cast<int>(number);
        } else if (entry.first == "min") {
            spec.minimum = number;
        } else if (entry.first == "max") {
            spec.maximum = number;
        } else {
            spec.limit = static_cast<int>(number);
        }
    }
    return Status::Ok;
}

bool engine::validate_filter(const FilterSpec &spec, int players) {
    if (spec.has_player && (spec.player < 1 || spec.player > players)) {
        return false;
    }
    if (spec.minimum > spec.maximum) {
        return false;
    }
    return spec.limit >= 1 && spec.limit <= 1000;
}

bool engine::filter_match(const Roll &roll, const FilterSpec &spec) {
    if (spec.has_player && roll.player != spec.player) {
        return false;
    }
    return roll.total >= spec.minimum && roll.total <= spec.maximum;
}

vector<Roll> engine::ordered(const vector<Roll> &records, bool descending) {
    vector<Roll> rows = records;
    sort(rows.begin(), rows.end(), [descending](const Roll &left, const Roll &right) {
        if (left.total != right.total) {
            return descending ? left.total > right.total : left.total < right.total;
        }
        return left.seq < right.seq;
    });
    return rows;
}

vector<Roll> engine::select(const vector<Roll> &records, const FilterSpec &spec) {
    vector<Roll> candidates;
    for (const Roll &roll : records) {
        if (filter_match(roll, spec)) {
            candidates.push_back(roll);
        }
    }
    vector<Roll> rows = ordered(candidates, spec.descending);
    if (static_cast<int>(rows.size()) > spec.limit) {
        rows.resize(static_cast<size_t>(spec.limit));
    }
    return rows;
}

vector<string> engine::render_selection(const vector<Roll> &rows) {
    vector<string> lines = {"OK FILTER count=" + to_string(rows.size())};
    for (const Roll &row : rows) {
        string dice;
        for (size_t index = 0; index < row.dice.size(); ++index) {
            if (index > 0) {
                dice += ",";
            }
            dice += to_string(row.dice[index]);
        }
        lines.push_back("ROW seq=" + to_string(row.seq) +
                        " player=" + to_string(row.player) +
                        " round=" + to_string(row.round) +
                        " dice=" + dice +
                        " total=" + to_string(row.total));
    }
    return lines;
}
