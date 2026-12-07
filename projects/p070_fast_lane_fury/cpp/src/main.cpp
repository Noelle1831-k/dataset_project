#include "app.hpp"

#include <iostream>

using namespace std;

static string upper_of(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

static string trim_of(const string &text) {
    size_t start = 0;
    size_t end = text.size();
    while (start < end && isspace(static_cast<unsigned char>(text[start]))) {
        start += 1;
    }
    while (end > start && isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(start, end - start);
}

static bool bounded(const string &text, int low, int high, int &out, string &err) {
    long long value = 0;
    if (!parse_int(text, value)) {
        err = "ERR ARGS";
        return false;
    }
    if (value < low || value > high) {
        err = "ERR RANGE";
        return false;
    }
    out = static_cast<int>(value);
    err = "";
    return true;
}

static vector<string> cmd_add(State &state, vector<State> &history, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 5) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!valid_token(args[0], 16) || !valid_token(args[1], 20)) {
        out.push_back("ERR ARGS");
        return out;
    }
    int speed = 0;
    int grip = 0;
    int rel = 0;
    string err;
    if (!bounded(args[2], 50, 400, speed, err) ||
        !bounded(args[3], 10, 100, grip, err) ||
        !bounded(args[4], 1, 100, rel, err)) {
        out.push_back(err);
        return out;
    }
    if (find_car(state, args[0]) != NULL) {
        out.push_back("ERR DUP_ID");
        return out;
    }
    push_snapshot(history, state);
    const char *bad = add_car(state, args[0], args[1], speed, grip, rel);
    if (bad != NULL) {
        out.push_back("ERR " + string(bad));
        return out;
    }
    out.push_back("OK ADD " + args[0]);
    return out;
}

static vector<string> cmd_upd(State &state, vector<State> &history, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 3) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!valid_token(args[0], 16)) {
        out.push_back("ERR ARGS");
        return out;
    }
    int low = 0;
    int high = 0;
    if (!field_bounds(args[1], low, high)) {
        out.push_back("ERR BAD_FIELD");
        return out;
    }
    int value = 0;
    string err;
    if (!bounded(args[2], low, high, value, err)) {
        out.push_back(err);
        return out;
    }
    if (find_car(state, args[0]) == NULL) {
        out.push_back("ERR NOT_FOUND");
        return out;
    }
    push_snapshot(history, state);
    update_car(state, args[0], args[1], value);
    out.push_back("OK UPD " + args[0] + " " + args[1] + " " + to_string(value));
    return out;
}

static vector<string> cmd_del(State &state, vector<State> &history, const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!valid_token(args[0], 16)) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (find_car(state, args[0]) == NULL) {
        out.push_back("ERR NOT_FOUND");
        return out;
    }
    push_snapshot(history, state);
    delete_car(state, args[0]);
    out.push_back("OK DEL " + args[0]);
    return out;
}

static vector<string> cmd_race(State &state, vector<State> &history, const vector<string> &args) {
    vector<string> out;
    string track;
    if (args.size() != 2 || !parse_track(args[0], track) || !valid_token(args[1], 16)) {
        out.push_back("ERR ARGS");
        return out;
    }
    Car *car = find_car(state, args[1]);
    if (car == NULL) {
        out.push_back("ERR NOT_FOUND");
        return out;
    }
    if (static_cast<int>(state.results.size()) >= kMaxResults) {
        out.push_back("ERR FULL");
        return out;
    }
    push_snapshot(history, state);
    int total = 0;
    if (!record_race(state, track, *car, total)) {
        out.push_back("ERR FULL");
        return out;
    }
    out.push_back("OK RACE " + track + " " + car->id + " " + to_string(total));
    return out;
}

static vector<string> cmd_rank(State &state, const vector<string> &args) {
    vector<string> out;
    string track;
    if (args.size() < 1 || args.size() > 2 || !parse_track(args[0], track)) {
        out.push_back("ERR ARGS");
        return out;
    }
    int limit = kDefaultLimit;
    if (args.size() == 2) {
        string err;
        if (!bounded(args[1], 1, kMaxLimit, limit, err)) {
            out.push_back(err);
            return out;
        }
        limit = clamp_limit(limit);
    }
    vector<RaceResult> rows;
    rank_track(state, track, limit, rows);
    out.push_back("RANK " + track + " " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(to_string(i + 1) + " " + rows[i].car + " " + to_string(rows[i].ms));
    }
    return out;
}

static vector<string> cmd_list(const State &state, const vector<string> &args) {
    vector<string> out;
    if (args.size() > 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    int min_speed = 0;
    if (args.size() == 1) {
        long long value = 0;
        if (!parse_int(args[0], value)) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (value > 2000000000LL) {
            min_speed = 2000000000;
        } else if (value < -2000000000LL) {
            min_speed = -2000000000;
        } else {
            min_speed = static_cast<int>(value);
        }
    }
    vector<Car> cars;
    list_cars(state, min_speed, cars);
    out.push_back("LIST " + to_string(cars.size()));
    for (size_t i = 0; i < cars.size(); i += 1) {
        out.push_back(cars[i].id + " " + cars[i].name + " " + to_string(cars[i].speed) + " " +
                      to_string(cars[i].grip) + " " + to_string(cars[i].reliability));
    }
    return out;
}

vector<string> dispatch(State &state, vector<State> &history, const string &line) {
    vector<string> parts = tokenize(line);
    vector<string> out;
    if (parts.empty()) {
        return out;
    }
    string cmd = upper_of(parts[0]);
    vector<string> args(parts.begin() + 1, parts.end());
    if (cmd == "ADD") {
        return cmd_add(state, history, args);
    }
    if (cmd == "UPD") {
        return cmd_upd(state, history, args);
    }
    if (cmd == "DEL") {
        return cmd_del(state, history, args);
    }
    if (cmd == "RACE") {
        return cmd_race(state, history, args);
    }
    if (cmd == "RANK") {
        return cmd_rank(state, args);
    }
    if (cmd == "LIST") {
        return cmd_list(state, args);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
            return out;
        }
        out.push_back(format_stats(compute_stats(state)));
        return out;
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (!rewind(history, state)) {
            out.push_back("ERR EMPTY");
            return out;
        }
        out.push_back("OK UNDO");
        return out;
    }
    out.push_back("ERR INVALID_CMD");
    return out;
}

int main() {
    State state = new_state();
    vector<State> history;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_of(raw);
        if (line.empty()) {
            continue;
        }
        if (upper_of(line) == "QUIT") {
            break;
        }
        vector<string> out = dispatch(state, history, line);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
