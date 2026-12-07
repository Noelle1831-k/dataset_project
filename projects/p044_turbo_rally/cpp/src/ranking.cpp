#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

static const vector<string> STATUS_NAMES = {"ready", "racing", "finished", "retired"};

RankKey rank_key(const Vehicle &vehicle) {
    RankKey key;
    int code = vehicle.status;
    if (code == FINISHED) {
        key.kind = 0;
        key.first = vehicle.total_ms;
        key.second = 0;
    } else if (code == RACING) {
        key.kind = 1;
        key.first = -vehicle.done;
        key.second = vehicle.total_ms;
    } else if (code == READY) {
        key.kind = 2;
        key.first = 0;
        key.second = 0;
    } else {
        key.kind = 3;
        key.first = -vehicle.done;
        key.second = 0;
    }
    key.vid = vehicle.vid;
    return key;
}

bool rank_less(const Vehicle &left, const Vehicle &right) {
    RankKey a = rank_key(left);
    RankKey b = rank_key(right);
    if (a.kind != b.kind) {
        return a.kind < b.kind;
    }
    if (a.first != b.first) {
        return a.first < b.first;
    }
    if (a.second != b.second) {
        return a.second < b.second;
    }
    return a.vid < b.vid;
}

vector<Vehicle> ordered(const Store &store) {
    vector<Vehicle> rows = store.vehicles;
    sort(rows.begin(), rows.end(), rank_less);
    return rows;
}

vector<Vehicle> top_rows(const Store &store, int limit) {
    vector<Vehicle> rows = ordered(store);
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

string format_row(int position, const Vehicle &vehicle) {
    return to_string(position) + " " + vehicle.vid + " " +
           STATUS_NAMES[static_cast<size_t>(vehicle.status)] + " " +
           to_string(vehicle.total_ms) + " " + to_string(vehicle.damage);
}

vector<string> do_rank(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 1, 2)) {
        return {ERR_ARGS};
    }
    int limit = CAPACITY;
    if (tokens.size() == 2) {
        if (!parse_integer(tokens[1], limit)) {
            return {ERR_NUM};
        }
        if (!in_range(limit, 1, CAPACITY)) {
            return {ERR_RANGE};
        }
    }
    vector<Vehicle> rows = top_rows(store, limit);
    vector<string> lines;
    lines.push_back("RANK " + to_string(rows.size()));
    int position = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(format_row(position, rows[i]));
        position += 1;
    }
    return lines;
}

vector<Vehicle> finished_rows(const Store &store) {
    vector<Vehicle> out;
    vector<Vehicle> rows = ordered(store);
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].status == FINISHED) {
            out.push_back(rows[i]);
        }
    }
    return out;
}
