#include "app.hpp"

vector<string> topK(const Store &store, int k) {
    vector<const Entry *> rows;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        if (store.entries[i].kind == "exp") {
            rows.push_back(&store.entries[i]);
        }
    }
    sort(rows.begin(), rows.end(), [](const Entry *a, const Entry *b) {
        if (a->amount != b->amount) {
            return a->amount > b->amount;
        }
        return a->eid < b->eid;
    });
    vector<string> lines;
    int used = 0;
    size_t index = 0;
    while (index < rows.size() && used < k) {
        const Entry *item = rows[index];
        used += 1;
        lines.push_back("T " + to_string(used) + " " + to_string(item->eid) + " " + item->category + " " + to_string(item->amount));
        index += 1;
    }
    lines.push_back("END " + to_string(used));
    return lines;
}

pair<string, int> bestCategory(const Store &store) {
    vector<pair<string, int>> totals;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        const Entry &item = store.entries[i];
        if (item.kind != "exp") {
            continue;
        }
        bool found = false;
        for (size_t j = 0; j < totals.size(); j += 1) {
            if (totals[j].first == item.category) {
                totals[j].second += item.amount;
                found = true;
                break;
            }
        }
        if (!found) {
            totals.push_back(make_pair(item.category, item.amount));
        }
    }
    sort(totals.begin(), totals.end(), [](const pair<string, int> &a, const pair<string, int> &b) {
        return a.first < b.first;
    });
    if (totals.empty()) {
        return make_pair(string("-"), 0);
    }
    pair<string, int> best = totals[0];
    for (size_t i = 1; i < totals.size(); i += 1) {
        if (totals[i].second > best.second) {
            best = totals[i];
        }
    }
    return best;
}
