#include "app.hpp"

using namespace std;

string build_stats(Game &game) {
    if (!game.ready) {
        return "ERR STATE";
    }
    int unexplored = count_status(game, STATUS_UNEXPLORED);
    int cleared = count_status(game, STATUS_CLEARED);
    int failed = count_status(game, STATUS_FAILED);
    long long loot = 0;
    int best_depth = 0;
    for (const Room &room : game.rooms) {
        if (room.status == STATUS_CLEARED) {
            loot += static_cast<long long>(room.reward) + room.depth * 10;
            if (room.depth > best_depth) {
                best_depth = room.depth;
            }
        }
    }
    long long average = cleared > 0 ? loot / cleared : 0;
    int dead_flag = game.dead ? 1 : 0;
    return "STATS rooms=" + to_string(game.rooms.size()) + " unexplored=" + to_string(unexplored)
        + " cleared=" + to_string(cleared) + " failed=" + to_string(failed)
        + " gold=" + to_string(game.gold) + " hp=" + to_string(game.hp)
        + " loot=" + to_string(loot) + " avg_reward=" + to_string(average)
        + " best_depth=" + to_string(best_depth) + " actions=" + to_string(game.history.size())
        + " dead=" + to_string(dead_flag);
}
