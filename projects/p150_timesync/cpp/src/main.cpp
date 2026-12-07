// Command router and stdin -> stdout execution loop.

#include "app.hpp"
#include <array>
#include <iostream>

using namespace std;

namespace ts {

static string pack(const vector<string> &lines) {
    string out;
    for (size_t i = 0; i < lines.size(); i += 1) {
        if (i > 0) {
            out += "\n";
        }
        out += lines[i];
    }
    return out;
}

static string dispatch(Store &st, History &hist, const vector<string> &parts) {
    string cmd = parts[0];
    vector<string> args(parts.begin() + 1, parts.end());
    if (cmd == "ADD") {
        return do_add(st, hist, args);
    }
    if (cmd == "UPD") {
        if ((int)args.size() != 4) {
            return "ERR ARGS";
        }
        return do_upd(st, hist, args);
    }
    if (cmd == "DEL") {
        if ((int)args.size() != 1) {
            return "ERR ARGS";
        }
        return do_del(st, hist, args);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return do_undo(st, hist, args);
    }
    if (cmd == "LIST") {
        if ((int)args.size() != 2) {
            return "ERR ARGS";
        }
        int lo = 0;
        int hi = 0;
        string err;
        if (!parse_window(args, &lo, &hi, &err)) {
            return err;
        }
        vector<Task> rows = range_scan(st, lo, hi);
        vector<string> lines;
        lines.push_back("LIST " + to_string(rows.size()));
        for (int i = 0; i < (int)rows.size(); i += 1) {
            lines.push_back(format_task(rows[i]));
        }
        return pack(lines);
    }
    if (cmd == "TOP") {
        if ((int)args.size() != 1) {
            return "ERR ARGS";
        }
        int k = 0;
        if (!parse_uint(args[0], &k)) {
            return "ERR RANGE";
        }
        vector<Task> rows = top_k(st, k);
        vector<string> lines;
        lines.push_back("TOP " + to_string(rows.size()));
        for (int i = 0; i < (int)rows.size(); i += 1) {
            lines.push_back(to_string(rows[i].tid) + " " + to_string(rows[i].prio) + " " +
                            to_string(rows[i].start) + " " + to_string(rows[i].dur) + " " + rows[i].title);
        }
        return pack(lines);
    }
    if (cmd == "PLAN") {
        if ((int)args.size() != 2) {
            return "ERR ARGS";
        }
        int lo = 0;
        int hi = 0;
        string err;
        if (!parse_window(args, &lo, &hi, &err)) {
            return err;
        }
        int prio = 0;
        int count = 0;
        int minutes = 0;
        vector<Task> rows = plan_window(st, lo, hi, &prio, &count, &minutes);
        vector<string> lines;
        lines.push_back("PLAN " + to_string(prio) + " " + to_string(count) + " " + to_string(minutes));
        for (int i = 0; i < (int)rows.size(); i += 1) {
            lines.push_back(format_task(rows[i]));
        }
        return pack(lines);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return stats_report(st);
    }
    if (cmd == "FIND") {
        if (args.empty()) {
            return "ERR ARGS";
        }
        string needle = join_title(parts, 1);
        vector<Task> rows = keyword_scan(st, needle);
        vector<string> lines;
        lines.push_back("FIND " + to_string(rows.size()));
        for (int i = 0; i < (int)rows.size(); i += 1) {
            lines.push_back(format_task(rows[i]));
        }
        return pack(lines);
    }
    return "ERR CMD";
}

}

using namespace ts;

int main() {
    Store st;
    History hist;
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        cout << dispatch(st, hist, parts) << "\n";
    }
    return 0;
}

