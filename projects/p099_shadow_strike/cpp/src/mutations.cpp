#include "app.hpp"

using namespace std;

static string lowerText(string value) {
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });
    return value;
}

string addTarget(GameState &state, History &history, const string &id,
                 const string &zone, int difficulty, int value) {
    if (!validName(zone)) {
        throw CommandError("BAD_ID");
    }
    if (storeFind(state, id) >= 0) {
        throw CommandError("DUP_ID");
    }
    if (static_cast<int>(state.targets.size()) >= MAX_TARGETS) {
        throw CommandError("FULL");
    }
    historyPush(history, state);
    storeAdd(state, id, zone, difficulty, value);
    state.turn += 1;
    return "OK ADD " + id;
}

string updateTarget(GameState &state, History &history, const string &id,
                    const string &field, const string &rawValue) {
    Target *target = storeGet(state, id);
    if (target == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    string name = lowerText(field);
    string newZone = target->zone;
    int newDifficulty = target->difficulty;
    int newValue = target->value;
    if (name == "zone") {
        if (!validName(rawValue)) {
            throw CommandError("BAD_ID");
        }
        newZone = rawValue;
    } else if (name == "difficulty") {
        newDifficulty = boundedInteger(rawValue, 1, 100);
    } else if (name == "value") {
        newValue = boundedInteger(rawValue, 0, 10000);
    } else {
        throw CommandError("BAD_FIELD");
    }
    historyPush(history, state);
    target->zone = newZone;
    target->difficulty = newDifficulty;
    target->value = newValue;
    state.turn += 1;
    return "OK UPDATE " + id + " " + name;
}

string removeTarget(GameState &state, History &history, const string &id) {
    int index = storeFind(state, id);
    if (index < 0) {
        throw CommandError("NOT_FOUND");
    }
    historyPush(history, state);
    storeRemoveAt(state, index);
    state.turn += 1;
    return "OK REMOVE " + id;
}

string strikeTarget(GameState &state, History &history, const string &id,
                    int power, int stealth) {
    Target *target = storeGet(state, id);
    if (target == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    if (target->status != 0) {
        throw CommandError("TARGET_DOWN");
    }
    historyPush(history, state);
    int effort = power * 3 + stealth * 2 + (100 - target->difficulty);
    target->attempts += 1;
    state.turn += 1;
    if (effort >= 240) {
        int gained = target->value * 2 + stealth * 5;
        state.score += gained;
        state.alert = max(0, state.alert - stealth * 2);
        state.combo += 1;
        target->status = 1;
        return "OK STRIKE " + id + " HIT " + to_string(gained) + " " +
               to_string(state.score) + " " + to_string(state.alert);
    }
    int penalty = power / 2;
    state.score -= penalty;
    state.alert = min(1000, state.alert + target->difficulty / 2 + 10);
    state.combo = 0;
    return "OK STRIKE " + id + " MISS " + to_string(state.score) + " " +
           to_string(state.alert);
}
