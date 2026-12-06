#include "app.hpp"

int average(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / (int)values.size();
}

int median(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int total_threat(State &state) {
    vector<Enemy *> alive = alive_enemies(state);
    int total = 0;
    for (size_t i = 0; i < alive.size(); i += 1) {
        total += 2 * alive[i]->hp + alive[i]->value;
    }
    return total;
}

string stat_line(State &state) {
    vector<Enemy *> alive = alive_enemies(state);
    vector<int> hps;
    for (size_t i = 0; i < alive.size(); i += 1) {
        hps.push_back(alive[i]->hp);
    }
    string text = "STATS tick=" + to_string(state.tick);
    text += " score=" + to_string(state.score);
    text += " credits=" + to_string(state.credits);
    text += " kills=" + to_string(state.kills);
    text += " hull=" + to_string(state.hull);
    text += " fuel=" + to_string(state.fuel);
    text += " level=" + to_string(state.level);
    text += " alive=" + to_string(alive.size());
    text += " threat=" + to_string(total_threat(state));
    text += " avg_hp=" + to_string(average(hps));
    text += " med_hp=" + to_string(median(hps));
    text += " collisions=" + to_string(state.collisions);
    return text;
}

string state_line(State &state) {
    string status = state.over ? "DESTROYED" : "ACTIVE";
    string text = "STATE tick=" + to_string(state.tick);
    text += " pos=" + to_string(state.px) + "," + to_string(state.py);
    text += " hull=" + to_string(state.hull);
    text += " fuel=" + to_string(state.fuel);
    text += " level=" + to_string(state.level);
    text += " score=" + to_string(state.score);
    text += " credits=" + to_string(state.credits);
    text += " kills=" + to_string(state.kills);
    text += " alive=" + to_string(count_alive(state));
    text += " collisions=" + to_string(state.collisions);
    text += " status=" + status;
    return text;
}

string op_stats(State &state) {
    if (state.width == 0) {
        return fail("NO_INIT");
    }
    return stat_line(state);
}

string op_state(State &state) {
    if (state.width == 0) {
        return fail("NO_INIT");
    }
    return state_line(state);
}
