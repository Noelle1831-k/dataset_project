#include "app.hpp"

using namespace std;

static const int KERNEL_RADIUS = 3;

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int exposure_of(int length_m) {
    int value = (length_m / 500) * 60;
    if (value > 600) {
        return 600;
    }
    return value;
}

int peak_shift(int hour) {
    if (hour >= 7 && hour <= 9) {
        return 900;
    }
    if (hour >= 17 && hour <= 19) {
        return 1100;
    }
    if (hour <= 4) {
        return -700;
    }
    return 0;
}

int kernel_weight(int hour, int other) {
    int delta = hour - other;
    if (delta < 0) {
        delta = -delta;
    }
    if (delta > 12) {
        delta = 24 - delta;
    }
    if (delta > KERNEL_RADIUS) {
        return 0;
    }
    return 4 - delta;
}

static int free_speed_of(const string &cls) {
    if (cls == "arterial") {
        return 55;
    }
    if (cls == "highway") {
        return 90;
    }
    if (cls == "express") {
        return 110;
    }
    return 40;
}

static int base_risk_of(const string &cls) {
    if (cls == "arterial") {
        return 3600;
    }
    if (cls == "highway") {
        return 3200;
    }
    if (cls == "express") {
        return 2800;
    }
    return 3000;
}

int obs_risk(const Segment &seg, const Obs &slot) {
    int free_speed = free_speed_of(seg.cls);
    int deficit = 0;
    if (slot.speed < free_speed) {
        deficit = ((free_speed - slot.speed) * 10000) / free_speed;
    }
    deficit = clamp_int(deficit, 0, 10000);
    int capacity = seg.lanes * 1200;
    int density = clamp_int((slot.vehicles * 10000) / capacity, 0, 10000);
    int value = (slot.occ * 6 + deficit * 3 + density) / 10;
    return clamp_int(value, 0, 10000);
}

int forecast(const Segment &seg, int hour) {
    int numerator = 0;
    int denominator = 0;
    int other = 0;
    while (other < 24) {
        const Obs *slot = slot_of(seg, other);
        if (slot != nullptr) {
            int weight = kernel_weight(hour, other);
            if (weight > 0) {
                numerator += weight * obs_risk(seg, *slot);
                denominator += weight;
            }
        }
        other += 1;
    }
    int base = 0;
    if (denominator > 0) {
        base = numerator / denominator;
    } else {
        base = base_risk_of(seg.cls);
    }
    int total = base + exposure_of(seg.length_m) + peak_shift(hour);
    return clamp_int(total, 0, 10000);
}

pair<int, int> peak_risk(const Segment &seg) {
    int best = -1;
    int best_hour = 0;
    int hour = 0;
    while (hour < 24) {
        int value = forecast(seg, hour);
        if (value > best) {
            best = value;
            best_hour = hour;
        }
        hour += 1;
    }
    return make_pair(best, best_hour);
}

string cmd_predict(Store &st, const vector<string> &tokens) {
    Segment *seg = nullptr;
    string err;
    if (!query_find(st, tokens[1], seg, err)) {
        return err;
    }
    int hour = 0;
    if (!parse_bounded(tokens[2], 0, MAX_HOUR, hour, err)) {
        return err;
    }
    int value = forecast(*seg, hour);
    return "PRED " + to_string(seg->sid) + " " + to_string(hour) + " " + to_string(value) +
           " " + level_for(value);
}

static bool row_first(const vector<int> &left, const vector<int> &right) {
    if (left[0] != right[0]) {
        return left[0] > right[0];
    }
    return left[1] < right[1];
}

string cmd_rank(Store &st, const vector<string> &tokens) {
    int k = 0;
    string err;
    if (!parse_bounded(tokens[1], 1, 256, k, err)) {
        return err;
    }
    vector<int> ids = store_ids(st);
    vector<vector<int> > rows;
    for (size_t i = 0; i < ids.size(); i += 1) {
        Segment *seg = store_get(st, ids[i]);
        pair<int, int> peak = peak_risk(*seg);
        vector<int> row;
        row.push_back(peak.first);
        row.push_back(seg->sid);
        row.push_back(peak.second);
        rows.push_back(row);
    }
    size_t i = 1;
    while (i < rows.size()) {
        vector<int> cur = rows[i];
        int j = (int)i - 1;
        while (j >= 0 && row_first(cur, rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = cur;
        i += 1;
    }
    string out = "";
    int emitted = 0;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if ((int)index >= k) {
            break;
        }
        if (emitted > 0) {
            out += "\n";
        }
        out += "RANK " + to_string(emitted + 1) + " " + to_string(rows[index][1]) + " " +
               to_string(rows[index][2]) + " " + to_string(rows[index][0]);
        emitted += 1;
    }
    if (!out.empty()) {
        out += "\n";
    }
    out += "TOTAL " + to_string(emitted);
    return out;
}
