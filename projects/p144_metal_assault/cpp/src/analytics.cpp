#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

vector<int> scoreValues(const World &world) {
    vector<int> values;
    for (int i = 0; i < (int)world.soldiers.size(); i++) {
        values.push_back(world.soldiers[i].score);
    }
    return values;
}

int meanOf(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < (int)values.size(); i++) {
        total += values[i];
    }
    return total / (int)values.size();
}

int medianOf(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    return values[values.size() / 2];
}

int maxOf(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int best = values[0];
    for (int i = 1; i < (int)values.size(); i++) {
        if (values[i] > best) {
            best = values[i];
        }
    }
    return best;
}

int ammoTotal(const World &world) {
    int total = 0;
    for (int i = 0; i < (int)world.soldiers.size(); i++) {
        total += world.soldiers[i].ammo;
    }
    return total;
}

string statsReport(const World &world) {
    int alive = (int)livingEnemies(world).size();
    vector<int> values = scoreValues(world);
    int kills = squadKills(world);
    int score = squadScore(world);
    return "STATS soldiers=" + to_string((int)world.soldiers.size()) +
           " enemies_alive=" + to_string(alive) +
           " enemies_total=" + to_string((int)world.enemies.size()) +
           " kills=" + to_string(kills) + " score_total=" + to_string(score) +
           " score_mean=" + to_string(meanOf(values)) +
           " score_median=" + to_string(medianOf(values)) +
           " score_max=" + to_string(maxOf(values)) +
           " funds=" + to_string(world.funds) +
           " ammo_total=" + to_string(ammoTotal(world));
}

}  // namespace app
