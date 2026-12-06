#include "app.hpp"

using namespace std;

static bool check_id(const string &tok, int &value) {
    if (!parse_range(tok, 1, 1000000, value)) {
        cout << "ERR BAD_ID" << "\n";
        return false;
    }
    return true;
}

static bool check_fields(const vector<string> &toks, size_t at, int &sev, int &dur) {
    if (!parse_range(toks[at], 1, 10, sev)) {
        cout << "ERR BAD_SEVERITY" << "\n";
        return false;
    }
    if (!parse_range(toks[at + 1], 1, 1440, dur)) {
        cout << "ERR BAD_DURATION" << "\n";
        return false;
    }
    return true;
}

void handle_add(App &app, const vector<string> &toks) {
    int ident = 0;
    if (!check_id(toks[1], ident)) {
        return;
    }
    int day = 0;
    if (!parse_range(toks[2], 0, 999, day)) {
        cout << "ERR BAD_DAY" << "\n";
        return;
    }
    if (!is_symptom(toks[3])) {
        cout << "ERR BAD_SYMPTOM" << "\n";
        return;
    }
    int severity = 0;
    int duration = 0;
    if (!check_fields(toks, 4, severity, duration)) {
        return;
    }
    if (by_id(app, ident) != NULL) {
        cout << "ERR DUP_ID" << "\n";
        return;
    }
    Entry item;
    item.id = ident;
    item.day = day;
    item.symptom = toks[3];
    item.severity = severity;
    item.duration = duration;
    if (!append_record(app, item)) {
        cout << "ERR CAPACITY" << "\n";
        return;
    }
    hist_record(app, ident, NULL);
    cout << "OK " << ident << "\n";
}

void handle_update(App &app, const vector<string> &toks) {
    int ident = 0;
    if (!check_id(toks[1], ident)) {
        return;
    }
    int severity = 0;
    int duration = 0;
    if (!check_fields(toks, 2, severity, duration)) {
        return;
    }
    Entry *item = by_id(app, ident);
    if (item == NULL) {
        cout << "ERR NOT_FOUND" << "\n";
        return;
    }
    hist_record(app, ident, item);
    item->severity = severity;
    item->duration = duration;
    cout << "OK " << ident << "\n";
}

void handle_del(App &app, const vector<string> &toks) {
    int ident = 0;
    if (!check_id(toks[1], ident)) {
        return;
    }
    int index = find_index(app, ident);
    if (index < 0) {
        cout << "ERR NOT_FOUND" << "\n";
        return;
    }
    hist_record(app, ident, &app.records[index]);
    remove_at(app, index);
    cout << "OK " << ident << "\n";
}
