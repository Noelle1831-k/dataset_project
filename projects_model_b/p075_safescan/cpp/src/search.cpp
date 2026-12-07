#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> STATUSES = {
    STATUS_CLEAN, STATUS_SUSPECT, STATUS_INFECTED, STATUS_QUARANTINED,
};

bool contains(const vector<string> &pool, const string &value) {
    return find(pool.begin(), pool.end(), value) != pool.end();
}

}

bool compare_rank(const Record &left, const Record &right) {
    if (left.risk != right.risk) {
        return left.risk > right.risk;
    }
    if (left.size_kb != right.size_kb) {
        return left.size_kb > right.size_kb;
    }
    return left.id < right.id;
}

vector<Record> order_records(const vector<Record> &rows) {
    vector<Record> ordered = rows;
    sort(ordered.begin(), ordered.end(), compare_rank);
    return ordered;
}

bool is_filter_mode(const string &mode) {
    return mode == "status" || mode == "minrisk" || mode == "maxrisk" ||
           mode == "minsize" || mode == "path";
}

bool matches(const Record &rec, const string &mode, i64 number, const string &text) {
    if (mode == "status") {
        return status_of(rec) == text;
    }
    if (mode == "minrisk") {
        return rec.risk >= number;
    }
    if (mode == "maxrisk") {
        return rec.risk <= number;
    }
    if (mode == "minsize") {
        return rec.size_kb >= number;
    }
    return rec.path.find(text) != string::npos;
}

bool decode_filter(const string &mode, const string &token, i64 &number, string &text) {
    if (mode == "status") {
        if (!contains(STATUSES, token)) {
            return false;
        }
        text = token;
        return true;
    }
    if (mode == "minrisk" || mode == "maxrisk") {
        return parse_uint(token, 0, MAX_RISK, number);
    }
    if (mode == "minsize") {
        return parse_uint(token, 1, MAX_SIZE, number);
    }
    if (token.empty() || token.size() > 48) {
        return false;
    }
    text = token;
    return true;
}

vector<string> filter_lines(const vector<Record> &rows, const string &mode,
                            i64 number, const string &text) {
    vector<string> lines;
    for (const Record &rec : order_records(rows)) {
        if (!matches(rec, mode, number, text)) {
            continue;
        }
        lines.push_back(rec.id + " " + status_of(rec) + " " + to_string(rec.risk) +
                        " " + to_string(rec.size_kb) + " " + rec.path);
    }
    return lines;
}

vector<string> leaderboard_lines(const vector<Record> &rows, size_t k) {
    vector<string> lines;
    vector<Record> ordered = order_records(rows);
    size_t limit = min(k, ordered.size());
    for (size_t index = 0; index < limit; ++index) {
        const Record &rec = ordered[index];
        lines.push_back(to_string(index + 1) + " " + rec.id + " " + to_string(rec.risk) +
                        " " + status_of(rec));
    }
    return lines;
}

}
