#include "common.hpp"

using namespace std;
using namespace engine;

vector<Player> engine::filter_players(const vector<Player> &players,
                                      const string &role, i64 minRating) {
    vector<Player> selected;
    for (const Player &player : players) {
        if (!role.empty() && player.role != role) {
            continue;
        }
        if (player.rating < minRating) {
            continue;
        }
        selected.push_back(player);
    }
    return selected;
}

vector<Player> engine::sort_players(const vector<Player> &players,
                                    const string &field, const string &order) {
    vector<Player> ordered = players;
    const bool descending = order == "desc";
    stable_sort(ordered.begin(), ordered.end(),
                [&field, descending](const Player &left, const Player &right) {
        if (field == "id") {
            if (left.id == right.id) {
                return false;
            }
            return descending ? left.id > right.id : left.id < right.id;
        }
        i64 difference = 0;
        if (field == "rating") {
            difference = left.rating - right.rating;
        } else if (field == "wage") {
            difference = left.wage - right.wage;
        } else {
            difference = left.form - right.form;
        }
        if (difference != 0) {
            return descending ? difference > 0 : difference < 0;
        }
        return left.id < right.id;
    });
    return ordered;
}

vector<Player> engine::top_players(const vector<Player> &players, i64 limit) {
    vector<Player> ranked = players;
    sort(ranked.begin(), ranked.end(),
         [](const Player &left, const Player &right) {
        if (left.rating != right.rating) {
            return left.rating > right.rating;
        }
        if (left.form != right.form) {
            return left.form > right.form;
        }
        return left.id < right.id;
    });
    if (static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
