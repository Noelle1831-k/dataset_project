#include "app.hpp"

using namespace std;

bool parse_target_args(const vector<string> &args, Target &parsed,
                       string &error) {
    if (args.size() != 4) {
        error = "ERR ARGS";
        return false;
    }
    if (!valid_identifier(args[0])) {
        error = "ERR ID";
        return false;
    }
    int priority = 0;
    int distance = 0;
    int value = 0;
    bool priority_ok = parse_integer(args[1], priority);
    bool distance_ok = parse_integer(args[2], distance);
    bool value_ok = parse_integer(args[3], value);
    if (!priority_ok || !distance_ok || !value_ok) {
        error = "ERR ARGS";
        return false;
    }
    if (!within(priority, 1, 100) || !within(distance, 1, 1500)) {
        error = "ERR RANGE";
        return false;
    }
    if (!within(value, 0, 10000)) {
        error = "ERR RANGE";
        return false;
    }
    parsed.id = args[0];
    parsed.priority = priority;
    parsed.distance = distance;
    parsed.value = value;
    parsed.status = ACTIVE;
    return true;
}

vector<string> command_init(const vector<string> &args, State &state,
                            History &history) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    int wind = 0;
    int visibility = 0;
    if (!parse_integer(args[0], wind) || !parse_integer(args[1], visibility)) {
        return {"ERR ARGS"};
    }
    if (!within(wind, -20, 20) || !within(visibility, 1, 100)) {
        return {"ERR RANGE"};
    }
    reset_state(state);
    history_clear(history);
    state.initialized = true;
    state.wind = wind;
    state.visibility = visibility;
    string line = "OK INIT wind=" + to_string(wind) + " vis=";
    line += to_string(visibility) + " ammo=" + to_string(state.ammo);
    line += " alert=" + to_string(state.alert) + " score=";
    line += to_string(state.score);
    return {line};
}

vector<string> command_add(const vector<string> &args, State &state,
                           History &history) {
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (state.failed) {
        return {"ERR FAILED"};
    }
    Target parsed;
    string error;
    if (!parse_target_args(args, parsed, error)) {
        return {error};
    }
    if (find_target(state, parsed.id) >= 0) {
        return {"ERR DUP"};
    }
    if (static_cast<int>(state.targets.size()) >= MAX_TARGETS) {
        return {"ERR FULL"};
    }
    history_record(history, state);
    add_target(state, parsed.id, parsed.priority, parsed.distance, parsed.value);
    return {"OK ADD " + parsed.id};
}

vector<string> command_update(const vector<string> &args, State &state,
                              History &history) {
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (state.failed) {
        return {"ERR FAILED"};
    }
    Target parsed;
    string error;
    if (!parse_target_args(args, parsed, error)) {
        return {error};
    }
    int index = find_target(state, parsed.id);
    if (index < 0) {
        return {"ERR NOTFOUND"};
    }
    if (state.targets[index].status != ACTIVE) {
        return {"ERR STATE"};
    }
    history_record(history, state);
    state.targets[index].priority = parsed.priority;
    state.targets[index].distance = parsed.distance;
    state.targets[index].value = parsed.value;
    return {"OK UPDATE " + parsed.id};
}

vector<string> command_shot(const vector<string> &args, State &state,
                            History &history) {
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (state.failed) {
        return {"ERR FAILED"};
    }
    if (args.size() != 1 || !valid_identifier(args[0])) {
        return {"ERR ARGS"};
    }
    int index = find_target(state, args[0]);
    if (index < 0) {
        return {"ERR NOTFOUND"};
    }
    Target &target = state.targets[index];
    if (target.status != ACTIVE) {
        return {"ERR STATE"};
    }
    if (state.ammo <= 0) {
        return {"ERR NOAMMO"};
    }
    history_record(history, state);
    state.ammo -= 1;
    state.shots += 1;
    int drift = abs(state.wind) * target.distance / 100;
    int bonus = state.visibility / 4;
    int effective = target.distance + drift - bonus;
    string prefix;
    if (target.distance <= 1200 && effective <= 1000) {
        int points = target.value + target.priority * 10;
        points -= target.distance / 10 + abs(state.wind) * 5;
        if (points < 0) {
            points = 0;
        }
        state.score += points;
        state.hits += 1;
        state.alert = max(0, state.alert - 1);
        target.status = NEUTRALIZED;
        prefix = "HIT " + target.id + " +" + to_string(points);
    } else {
        state.score = max(0, state.score - 25);
        state.alert += 1;
        if (state.alert >= 5) {
            state.failed = 1;
        }
        prefix = "MISS " + target.id;
    }
    string line = prefix + " ammo=" + to_string(state.ammo);
    line += " alert=" + to_string(state.alert) + " score=";
    line += to_string(state.score) + " failed=" + to_string(state.failed);
    return {line};
}
