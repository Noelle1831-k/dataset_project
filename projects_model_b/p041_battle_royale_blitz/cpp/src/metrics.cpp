#include "common.hpp"

using namespace std;
using namespace engine;

string metrics::playerLine(const Player &player, i64 radius) {
    ostringstream out;
    out << "OK PLAYER id=" << player.id << " team=" << player.team
        << " weapon=" << player.weapon << " hp=" << player.hp
        << " armor=" << player.armor << " kills=" << player.kills
        << " deaths=" << player.deaths << " status=" << playerStatus(player)
        << " x=" << player.x << " y=" << player.y << " kits=" << player.kits
        << " score=" << playerScore(player, radius);
    return out.str();
}

string metrics::statsLine(const Registry &registry, i64 tick, i64 radius) {
    vector<const Player *> players = registry.pointers();
    vector<i64> health;
    i64 total = 0;
    for (const Player *player : players) {
        health.push_back(player->hp);
        total += player->hp;
    }
    sort(health.begin(), health.end());
    i64 count = static_cast<i64>(players.size());
    i64 averageX100 = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
    i64 topScore = 0;
    i64 inZone = 0;
    for (const Player *player : players) {
        if (playerInZone(*player, radius)) ++inZone;
    }
    if (count > 0) {
        averageX100 = total * 100 / count;
        if (count % 2 != 0) {
            median = health[static_cast<size_t>(count / 2)];
        } else {
            median = (health[static_cast<size_t>(count / 2 - 1)] +
                      health[static_cast<size_t>(count / 2)]) / 2;
        }
        i64 index = max<i64>(0, (9 * count + 9) / 10 - 1);
        p90 = health[static_cast<size_t>(index)];
        for (i64 hp : health) {
            if (hp * 100 < averageX100) ++outliers;
        }
        topScore = playerScore(*players[0], radius);
        for (const Player *player : players) {
            topScore = max(topScore, playerScore(*player, radius));
        }
    }
    ostringstream out;
    out << "OK STATS players=" << count
        << " alive=" << registry.aliveCount()
        << " dead=" << registry.deadCount()
        << " avg_hp=" << (averageX100 / 100) << ".";
    if (averageX100 % 100 < 10) out << "0";
    out << (averageX100 % 100)
        << " median_hp=" << median
        << " p90_hp=" << p90
        << " min_hp=" << (health.empty() ? 0 : health.front())
        << " max_hp=" << (health.empty() ? 0 : health.back())
        << " outliers=" << outliers
        << " kills=" << registry.totalKills()
        << " in_zone=" << inZone
        << " top_score=" << topScore
        << " tick=" << tick
        << " zone=" << radius;
    return out.str();
}
