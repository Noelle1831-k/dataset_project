#include "app.hpp"

#include <algorithm>

using namespace std;

int ship_score(const Ship &ship) {
    return ship.kills * 1000 + ship.attack * 10 + ship.hull;
}

vector<RankItem> rank_ships(const GameState &state) {
    vector<RankItem> entries;
    for (const Ship &ship : state.ships) {
        if (ship.alive != 1) {
            continue;
        }
        RankItem item;
        item.id = ship.id;
        item.planet = ship.planet;
        item.kills = ship.kills;
        item.attack = ship.attack;
        item.hull = ship.hull;
        item.score = ship_score(ship);
        entries.push_back(item);
    }
    sort(entries.begin(), entries.end(), [](const RankItem &left,
                                            const RankItem &right) {
        if (left.kills != right.kills) {
            return left.kills > right.kills;
        }
        if (left.attack != right.attack) {
            return left.attack > right.attack;
        }
        if (left.hull != right.hull) {
            return left.hull > right.hull;
        }
        return left.id < right.id;
    });
    return entries;
}
