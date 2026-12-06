#include "app.hpp"

using namespace std;

bool matches(const Entry &item, const string &selector) {
    if (selector == "*") {
        return true;
    }
    return starts_with(item.symptom, selector);
}

int collect_matches(App &app, const string &selector, int *out) {
    int found = 0;
    int index = 0;
    while (index < (int)app.records.size()) {
        if (matches(app.records[index], selector)) {
            out[found] = index;
            found += 1;
        }
        index += 1;
    }
    return found;
}

bool listing_less(const Entry &left, const Entry &right) {
    if (left.severity != right.severity) {
        return left.severity > right.severity;
    }
    if (left.duration != right.duration) {
        return left.duration > right.duration;
    }
    return left.id < right.id;
}

static void sort_entries(Entry *items, int count) {
    int i = 1;
    while (i < count) {
        Entry key = items[i];
        int j = i - 1;
        while (j >= 0 && listing_less(key, items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
        i += 1;
    }
}

void handle_list(App &app, const vector<string> &toks) {
    const string &selector = toks[1];
    if (!is_selector(selector)) {
        cout << "ERR BAD_SYMPTOM" << "\n";
        return;
    }
    int picks[MAX_ENTRIES];
    int found = collect_matches(app, selector, picks);
    Entry rows[MAX_ENTRIES];
    for (int i = 0; i < found; i += 1) {
        rows[i] = app.records[picks[i]];
    }
    sort_entries(rows, found);
    for (int i = 0; i < found; i += 1) {
        cout << "R " << rows[i].id << " " << rows[i].day << " "
             << rows[i].symptom << " " << rows[i].severity << " "
             << rows[i].duration << "\n";
    }
    cout << "END " << found << "\n";
}

int count_symptoms(const App &app) {
    int names = 0;
    for (int i = 0; i < (int)app.records.size(); i += 1) {
        bool seen = false;
        for (int j = 0; j < i; j += 1) {
            if (app.records[j].symptom == app.records[i].symptom) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            names += 1;
        }
    }
    return names;
}
