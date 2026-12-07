#include "app.hpp"

using namespace std;

static bool compare_ids(const Enemy *a, const Enemy *b) {
    return strcmp(a->id.c_str(), b->id.c_str()) < 0;
}

vector<string> handle_list(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {err("ARGS")};
    }
    const string &wanted = tokens[1];
    int kind = -1;
    if (wanted != "ALL") {
        kind = kind_index(wanted);
        if (kind < 0) {
            return {err("KIND")};
        }
    }
    vector<Enemy *> rows;
    vector<Enemy *> alive = alive_enemies(game);
    for (size_t i = 0; i < alive.size(); i += 1) {
        if (kind >= 0 && alive[i]->kind != kind) {
            continue;
        }
        rows.push_back(alive[i]);
    }
    sort(rows.begin(), rows.end(), compare_ids);
    vector<string> lines;
    lines.push_back("OK LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        Enemy *enemy = rows[i];
        lines.push_back(enemy->id + " " + KIND_NAMES[enemy->kind] + " " +
                        to_string(enemy->x) + " " + to_string(enemy->y) + " " +
                        to_string(enemy->hp) + " " + to_string(enemy->bounty));
    }
    return lines;
}

vector<string> handle_state(Game &game, History &history,
                            const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {err("ARGS")};
    }
    return {"OK STATE level=" + to_string(game.level) + " hp=" +
            to_string(game.hp) + " maxhp=" + to_string(game.max_hp) +
            " weapon=" + to_string(game.weapon) + " shield=" +
            to_string(game.shield) + " engine=" + to_string(game.engine) +
            " credits=" + to_string(game.credits) + " kills=" +
            to_string(game.kills) + " alive=" + to_string(alive_count(game)) +
            " depth=" + to_string(history_depth(history))};
}
