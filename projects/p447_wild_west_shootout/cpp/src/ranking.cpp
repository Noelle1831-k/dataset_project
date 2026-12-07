#include "app.hpp"

#include <algorithm>

using namespace std;

bool fighterLess(const Fighter *left, const Fighter *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->power != right->power) {
        return left->power > right->power;
    }
    return left->id < right->id;
}

vector<const Fighter *> sortPool(vector<const Fighter *> pool) {
    sort(pool.begin(), pool.end(), fighterLess);
    return pool;
}

vector<const Fighter *> ranked(const Game &game, int limit, const string &role) {
    vector<const Fighter *> pool = filtered(game, role);
    vector<const Fighter *> ordered = sortPool(pool);
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(limit);
    }
    return ordered;
}

string renderRank(const Game &game, int limit, const string &role) {
    vector<const Fighter *> rows = ranked(game, limit, role);
    string output = "RANK " + to_string(rows.size());
    for (size_t index = 0; index < rows.size(); index += 1) {
        int position = static_cast<int>(index) + 1;
        output += "\n" + to_string(position) + " " + to_string(rows[index]->id) + " " + rows[index]->role;
        output += " " + to_string(rows[index]->score) + " " + to_string(rows[index]->hp);
        output += " " + to_string(rows[index]->ammo) + " " + to_string(rows[index]->power);
    }
    return output;
}
