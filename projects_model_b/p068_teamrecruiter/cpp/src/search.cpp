#include "common.hpp"
using namespace std;
using namespace engine;

struct SortValue {
    bool textual = false;
    i64 number = 0;
    string text;
};

static SortValue sort_value(const Player& player, const string& key) {
    if (key == "name") return {true, 0, player.name};
    if (key == "score") return {false, player.score, ""};
    if (key == "skill") return {false, player.skill, ""};
    if (key == "age") return {false, player.age, ""};
    return {false, player.fee, ""};
}

static bool player_before(const Player& left, const Player& right,
                          const string& key, const string& order) {
    SortValue a = sort_value(left, key);
    SortValue b = sort_value(right, key);
    if (a.textual != b.textual) return a.textual;
    if (a.textual && a.text != b.text) {
        return order == "asc" ? a.text < b.text : a.text > b.text;
    }
    if (!a.textual && a.number != b.number) {
        return order == "asc" ? a.number < b.number : a.number > b.number;
    }
    return left.id < right.id;
}

vector<Player> engine::shortlist(const vector<Player>& players, const string& role,
                                 i64 min_skill, const string& key,
                                 const string& order, i64 limit) {
    vector<Player> selected;
    for (const auto& player : players) {
        if (role != ROLE_ANY && player.role != role) continue;
        if (player.skill < min_skill) continue;
        selected.push_back(player);
    }
    sort(selected.begin(), selected.end(), [&](const Player& a, const Player& b) {
        return player_before(a, b, key, order);
    });
    if (limit > 0 && static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}
