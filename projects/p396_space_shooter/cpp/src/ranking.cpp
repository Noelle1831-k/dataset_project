#include "app.hpp"

using namespace std;

static bool compare_enemies(const Enemy *a, const Enemy *b) {
    int ta = threat(*a);
    int tb = threat(*b);
    if (ta != tb) {
        return ta > tb;
    }
    if (a->bounty != b->bounty) {
        return a->bounty > b->bounty;
    }
    return strcmp(a->id.c_str(), b->id.c_str()) < 0;
}

vector<string> handle_rank(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {err("ARGS")};
    }
    int k = 0;
    bool ok = parse_int(tokens[1], k);
    if (!ok || !in_range(k, 1, 50)) {
        return {err("RANGE")};
    }
    vector<Enemy *> rows = alive_enemies(game);
    sort(rows.begin(), rows.end(), compare_enemies);
    int shown = (int)rows.size();
    if (k < shown) {
        shown = k;
    }
    vector<string> lines;
    lines.push_back("OK RANK " + to_string(shown));
    int position = 0;
    while (position < shown) {
        Enemy *enemy = rows[position];
        lines.push_back(to_string(position + 1) + " " + enemy->id + " " +
                        to_string(threat(*enemy)));
        position += 1;
    }
    return lines;
}
