#include "app.hpp"

vector<string> listLines(const Store &store, const string *category) {
    vector<const Entry *> rows;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        const Entry &item = store.entries[i];
        if (category != nullptr && item.category != *category) {
            continue;
        }
        rows.push_back(&item);
    }
    sort(rows.begin(), rows.end(), [](const Entry *a, const Entry *b) {
        return a->eid < b->eid;
    });
    vector<string> lines;
    int total = 0;
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Entry *item = rows[i];
        string note = item->hasNote ? item->note : "-";
        lines.push_back("E " + to_string(item->eid) + " " + item->kind + " " + item->category + " " + to_string(item->amount) + " " + note);
        total += item->amount;
    }
    lines.push_back("END " + to_string((int)rows.size()) + " " + to_string(total));
    return lines;
}

int queryTotal(const Store &store, const string *category) {
    int total = 0;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        if (category != nullptr && store.entries[i].category != *category) {
            continue;
        }
        total += store.entries[i].amount;
    }
    return total;
}

vector<int> idsAscending(const Store &store) {
    vector<int> out;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        out.push_back(store.entries[i].eid);
    }
    sort(out.begin(), out.end());
    return out;
}
