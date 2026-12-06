#include "app.hpp"

#include <algorithm>

using namespace std;

int score(const Kingdom &kingdom) {
    int army = 0;
    for (int index = 0; index < 4; index += 1) {
        army += kingdom.army[index] * UNIT_ATK[index];
    }
    int buildings = 0;
    for (int index = 0; index < 5; index += 1) {
        buildings += kingdom.buildings[index] * BUILD_SCORE[index];
    }
    int resources = resource_total(kingdom) / 10;
    int total = army + buildings + resources + kingdom.lands * 50;
    if (kingdom.vassal) {
        total = total / 2;
    }
    return total;
}

vector<Kingdom *> order(App &app) {
    vector<Kingdom *> ranked;
    for (int index = 0; index < app.count; index += 1) {
        ranked.push_back(&app.kingdoms[index]);
    }
    sort(ranked.begin(), ranked.end(), [](const Kingdom *left, const Kingdom *right) {
        int left_score = score(*left);
        int right_score = score(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->kid < right->kid;
    });
    return ranked;
}
