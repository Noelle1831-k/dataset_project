#include "app.hpp"

using namespace std;

vector<const Fighter *> living(const Game &game) {
    vector<const Fighter *> result;
    for (size_t index = 0; index < game.fighters.size(); index += 1) {
        const Fighter &fighter = game.fighters[index];
        if (fighter.hp > 0) {
            result.push_back(&fighter);
        }
    }
    return result;
}

vector<const Fighter *> filtered(const Game &game, const string &role) {
    vector<const Fighter *> pool = living(game);
    if (role.empty()) {
        return pool;
    }
    vector<const Fighter *> selected;
    for (size_t index = 0; index < pool.size(); index += 1) {
        if (pool[index]->role == role) {
            selected.push_back(pool[index]);
        }
    }
    return selected;
}

RoleCounts roleCounts(const Game &game) {
    RoleCounts counts = {0, 0, 0};
    vector<const Fighter *> alive = living(game);
    for (size_t index = 0; index < alive.size(); index += 1) {
        if (alive[index]->role == "COWBOY") {
            counts.cowboys += 1;
        } else if (alive[index]->role == "OUTLAW") {
            counts.outlaws += 1;
        } else if (alive[index]->role == "CIVILIAN") {
            counts.civilians += 1;
        }
    }
    return counts;
}

int totalHp(const Game &game) {
    int total = 0;
    vector<const Fighter *> alive = living(game);
    for (size_t index = 0; index < alive.size(); index += 1) {
        total += alive[index]->hp;
    }
    return total;
}
