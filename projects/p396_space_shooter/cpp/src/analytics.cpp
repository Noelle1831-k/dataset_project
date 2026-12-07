#include "app.hpp"

using namespace std;

static int median_hp(vector<int> values) {
    if (values.size() == 0) {
        return 0;
    }
    sort(values.begin(), values.end());
    int n = (int)values.size();
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

vector<string> handle_stats(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {err("ARGS")};
    }
    vector<Enemy *> alive = alive_enemies(game);
    int count = (int)alive.size();
    int total = 0;
    vector<int> hps;
    for (size_t i = 0; i < alive.size(); i += 1) {
        total += alive[i]->hp;
        hps.push_back(alive[i]->hp);
    }
    int mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    int median = median_hp(hps);
    int destroyed = (int)game.enemies.size() - count;
    return {"OK STATS level=" + to_string(game.level) + " alive=" +
            to_string(count) + " destroyed=" + to_string(destroyed) + " shots=" +
            to_string(game.shots) + " kills=" + to_string(game.kills) +
            " credits=" + to_string(game.credits) + " hp=" + to_string(game.hp) +
            " maxhp=" + to_string(game.max_hp) + " meanhp=" + to_string(mean) +
            " medhp=" + to_string(median)};
}
