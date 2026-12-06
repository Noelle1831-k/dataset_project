#include "app.hpp"

using namespace std;

static bool rank_less(const Player &x, const Player &y) {
    if (x.kills != y.kills) {
        return x.kills > y.kills;
    }
    if (x.hp != y.hp) {
        return x.hp > y.hp;
    }
    if (x.weapon != y.weapon) {
        return x.weapon > y.weapon;
    }
    return x.id < y.id;
}

vector<Player> rank_order(const vector<Player> &players) {
    vector<Player> rows = players;
    sort(rows.begin(), rows.end(), rank_less);
    return rows;
}

vector<Player> rank_top(const vector<Player> &players, int limit) {
    vector<Player> rows = rank_order(players);
    if (limit < 0) {
        limit = 0;
    }
    if (limit > static_cast<int>(rows.size())) {
        limit = static_cast<int>(rows.size());
    }
    rows.resize(static_cast<size_t>(limit));
    return rows;
}

string rank_row(int pos, const Player &p) {
    return "RANK " + to_string(pos) + " " + p.id + " " + to_string(p.kills) + " " +
        to_string(p.hp) + " " + to_string(p.weapon) + " " + p.squad;
}

vector<string> do_rank(Arena *a, const vector<string> &args) {
    vector<string> lines;
    if (args.size() > 1) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    int limit = 10;
    if (args.size() == 1) {
        if (!parse_int(args[0], limit) || limit < 0) {
            lines.push_back("ERR BAD_ARGS");
            return lines;
        }
    }
    if (a == NULL) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    vector<Player> rows = rank_top(alive_players_copy(a), limit);
    int pos = 1;
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back(rank_row(pos, rows[i]));
        pos += 1;
    }
    lines.push_back("OK RANK " + to_string(rows.size()));
    return lines;
}
