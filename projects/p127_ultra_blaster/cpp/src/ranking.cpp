#include "app.hpp"

int threat(const Enemy &enemy) {
    return 2 * enemy.hp + enemy.value;
}

bool better(const Enemy &left, const Enemy &right) {
    int left_threat = threat(left);
    int right_threat = threat(right);
    if (left_threat != right_threat) {
        return left_threat > right_threat;
    }
    return left.id < right.id;
}

vector<Enemy *> order(State &state) {
    vector<Enemy *> ranked;
    vector<Enemy *> alive = alive_enemies(state);
    for (size_t i = 0; i < alive.size(); i += 1) {
        Enemy *enemy = alive[i];
        size_t pos = ranked.size();
        ranked.push_back(enemy);
        while (pos > 0 && better(*ranked[pos], *ranked[pos - 1])) {
            Enemy *swap = ranked[pos];
            ranked[pos] = ranked[pos - 1];
            ranked[pos - 1] = swap;
            pos -= 1;
        }
    }
    return ranked;
}

string op_rank(State &state, const vector<string> &args) {
    if (state.width == 0) {
        return fail("NO_INIT");
    }
    if (args.size() != 1) {
        return fail("ARGS");
    }
    int limit = 0;
    if (!bounded_uint(args[0], 0, RANK_MAX, limit)) {
        return fail("DOMAIN");
    }
    vector<Enemy *> ranked = order(state);
    int shown = limit;
    if (shown > (int)ranked.size()) {
        shown = (int)ranked.size();
    }
    string text = "RANK " + to_string(shown);
    int index = 0;
    while (index < shown) {
        const Enemy *enemy = ranked[index];
        text += "\nR " + to_string(index + 1) + " " + enemy->id + " " + to_string(threat(*enemy));
        index += 1;
    }
    return text;
}
