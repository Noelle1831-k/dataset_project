#include "app.hpp"

using namespace std;

static bool matches(const Enemy &enemy, const string &kind) {
    if (kind == "ALL") {
        return true;
    }
    return enemy.kind == kind;
}

vector<string> cmd_list(GameState &state, const vector<string> &args) {
    if (!state.initialized) {
        throw CmdError("NO_INIT");
    }
    if (args.size() != 2) {
        throw CmdError("ARGS");
    }
    string kind = args[0];
    bool known = kind == "ALL";
    for (size_t index = 0; index < KINDS.size(); index += 1) {
        if (KINDS[index] == kind) {
            known = true;
        }
    }
    if (!known) {
        throw CmdError("KIND");
    }
    int limit = parse_int_code(args[1], 0, 1000, "LIMIT");
    vector<Enemy> found;
    for (size_t index = 0; index < state.enemies.size(); index += 1) {
        if (matches(state.enemies[index], kind)) {
            found.push_back(state.enemies[index]);
        }
    }
    vector<Enemy> ordered = rank_enemies(found);
    int total = static_cast<int>(ordered.size());
    int stop = limit == 0 ? total : min(limit, total);
    vector<string> lines;
    lines.push_back("LIST count=" + to_string(stop));
    for (int pos = 0; pos < stop; pos += 1) {
        const Enemy &enemy = ordered[static_cast<size_t>(pos)];
        lines.push_back("ENEMY id=" + enemy.eid + " kind=" + enemy.kind + " hp=" + to_string(enemy.hp) +
                        " bounty=" + to_string(enemy.bounty) + " dist=" + to_string(enemy.dist) +
                        " speed=" + to_string(enemy.speed));
    }
    return lines;
}
