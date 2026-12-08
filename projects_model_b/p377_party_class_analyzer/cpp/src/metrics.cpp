#include "common.hpp"

namespace engine {

using namespace std;

i64 met_isqrt(i64 value) {
    if (value <= 0) {
        return 0;
    }
    i64 root = value;
    i64 guess = (root + 1) / 2;
    while (guess < root) {
        root = guess;
        guess = (root + value / root) / 2;
    }
    return root;
}

i64 met_median_low(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) / 2;
    return ordered[index];
}

i64 met_spread(const vector<i64> &values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    i64 mean = total / static_cast<i64>(count);
    i64 squares = 0;
    for (i64 value : values) {
        i64 delta = value - mean;
        squares += delta * delta;
    }
    return met_isqrt(squares / static_cast<i64>(count));
}

i64 met_balance_bp(i64 lowest, i64 highest) {
    if (highest <= 0) {
        return 0;
    }
    return (lowest * 1000) / highest;
}

namespace {

string pick_top(const vector<Member> &members) {
    const Member *best = nullptr;
    for (const Member &member : members) {
        if (best == nullptr || member.total() > best->total()) {
            best = &member;
        }
    }
    if (best == nullptr) {
        return "-";
    }
    return best->ident;
}

}  // namespace

string met_report_line(const Registry &registry) {
    vector<Member> members = registry.members();
    size_t count = members.size();
    i64 atk_total = 0;
    i64 def_total = 0;
    i64 sup_total = 0;
    registry.column_sums(atk_total, def_total, sup_total);
    if (count == 0) {
        return "REPORT count=0 atk_mean=0 def_mean=0 sup_mean=0 atk_median=0 sd_total=0 balance=0 top=-";
    }
    i64 atk_mean = atk_total / static_cast<i64>(count);
    i64 def_mean = def_total / static_cast<i64>(count);
    i64 sup_mean = sup_total / static_cast<i64>(count);
    vector<i64> atk_values;
    vector<i64> totals;
    for (const Member &member : members) {
        atk_values.push_back(member.atk);
        totals.push_back(member.total());
    }
    i64 atk_median = met_median_low(atk_values);
    i64 sd_total = met_spread(totals);
    i64 lowest = min(atk_total, min(def_total, sup_total));
    i64 highest = max(atk_total, max(def_total, sup_total));
    i64 balance = met_balance_bp(lowest, highest);
    string top = pick_top(members);
    string line = "REPORT count=" + to_string(count) + " atk_mean=" + to_string(atk_mean) +
                  " def_mean=" + to_string(def_mean) + " sup_mean=" + to_string(sup_mean) +
                  " atk_median=" + to_string(atk_median) + " sd_total=" + to_string(sd_total) +
                  " balance=" + to_string(balance) + " top=" + top;
    return line;
}

}  // namespace engine
