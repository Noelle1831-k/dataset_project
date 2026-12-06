#include "app.hpp"

using namespace std;

int risk_score(const Entry &item) {
    int base = item.severity * RISK_SCALE;
    int extra = (item.duration * RISK_SCALE) / RISK_DEN;
    return base + extra;
}

bool rank_less(const Entry &left, const Entry &right) {
    int leftRisk = risk_score(left);
    int rightRisk = risk_score(right);
    if (leftRisk != rightRisk) {
        return leftRisk > rightRisk;
    }
    if (left.severity != right.severity) {
        return left.severity > right.severity;
    }
    if (left.duration != right.duration) {
        return left.duration > right.duration;
    }
    return left.id < right.id;
}

static void sort_ranked(Entry *items, int count) {
    int i = 1;
    while (i < count) {
        Entry key = items[i];
        int j = i - 1;
        while (j >= 0 && rank_less(key, items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
        i += 1;
    }
}

void handle_rank(App &app, const vector<string> &toks) {
    int k = 0;
    if (!parse_range(toks[1], 1, 100, k)) {
        cout << "ERR BAD_K" << "\n";
        return;
    }
    int count = (int)app.records.size();
    Entry rows[MAX_ENTRIES];
    for (int i = 0; i < count; i += 1) {
        rows[i] = app.records[i];
    }
    sort_ranked(rows, count);
    int limit = k;
    if (limit > count) {
        limit = count;
    }
    for (int i = 0; i < limit; i += 1) {
        cout << "K " << rows[i].id << " " << risk_score(rows[i]) << "\n";
    }
    cout << "END " << limit << "\n";
}
