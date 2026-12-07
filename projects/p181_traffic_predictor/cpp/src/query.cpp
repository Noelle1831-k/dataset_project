#include "app.hpp"

using namespace std;

bool query_find(Store &st, const string &token, Segment *&seg, string &err) {
    int sid = 0;
    if (!parse_int(token, sid)) {
        err = "ERR TYPE";
        return false;
    }
    seg = store_get(st, sid);
    if (seg == nullptr) {
        err = "ERR NOTFOUND";
        return false;
    }
    err = "";
    return true;
}

bool query_match(const Segment &seg, const string &cls, int min_len, int max_len) {
    if (cls != "*" && seg.cls != cls) {
        return false;
    }
    if (seg.length_m < min_len) {
        return false;
    }
    if (seg.length_m > max_len) {
        return false;
    }
    return true;
}

static bool comes_before(const Segment *left, const Segment *right) {
    if (left->length_m != right->length_m) {
        return left->length_m < right->length_m;
    }
    return left->sid < right->sid;
}

void sort_by_length(vector<Segment *> &rows) {
    size_t i = 1;
    while (i < rows.size()) {
        Segment *cur = rows[i];
        int j = (int)i - 1;
        while (j >= 0 && !comes_before(rows[j], cur)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = cur;
        i += 1;
    }
}

vector<pair<int, const Obs *> > observed_hours(const Segment &seg) {
    vector<pair<int, const Obs *> > rows;
    int hour = 0;
    while (hour < 24) {
        const Obs *slot = slot_of(seg, hour);
        if (slot != nullptr) {
            rows.push_back(make_pair(hour, slot));
        }
        hour += 1;
    }
    return rows;
}

static string format_seg(const Segment &seg) {
    return "SEG " + to_string(seg.sid) + " " + seg.name + " " + seg.cls + " " +
           to_string(seg.lanes) + " " + to_string(seg.length_m);
}

string cmd_query(Store &st, const vector<string> &tokens) {
    string cls = tokens[1];
    if (cls != "*" && !parse_class(cls)) {
        return "ERR TYPE";
    }
    int min_len = 0;
    string err;
    if (!parse_bounded(tokens[2], 0, MAX_ID, min_len, err)) {
        return err;
    }
    int max_len = 0;
    if (!parse_bounded(tokens[3], 0, MAX_ID, max_len, err)) {
        return err;
    }
    if (min_len > max_len) {
        return "ERR RANGE";
    }
    vector<int> ids = store_ids(st);
    vector<Segment *> hits;
    for (size_t i = 0; i < ids.size(); i += 1) {
        Segment *seg = store_get(st, ids[i]);
        if (query_match(*seg, cls, min_len, max_len)) {
            hits.push_back(seg);
        }
    }
    sort_by_length(hits);
    string out = "";
    for (size_t i = 0; i < hits.size(); i += 1) {
        if (i > 0) {
            out += "\n";
        }
        out += format_seg(*hits[i]);
    }
    if (!out.empty()) {
        out += "\n";
    }
    out += "TOTAL " + to_string(hits.size());
    return out;
}
