#include "app.h"

void build_stats(Game *game) {
    if (!game->ready) {
        printf("ERR STATE\n");
        return;
    }
    int unexplored = count_status(game, STATUS_UNEXPLORED);
    int cleared = count_status(game, STATUS_CLEARED);
    int failed = count_status(game, STATUS_FAILED);
    long long loot = 0;
    int best_depth = 0;
    for (int index = 0; index < game->room_count; index += 1) {
        Room *room = &game->rooms[index];
        if (room->status == STATUS_CLEARED) {
            loot += (long long)room->reward + room->depth * 10;
            if (room->depth > best_depth) {
                best_depth = room->depth;
            }
        }
    }
    long long average = cleared > 0 ? loot / cleared : 0;
    int dead_flag = game->dead ? 1 : 0;
    printf("STATS rooms=%d unexplored=%d cleared=%d failed=%d gold=%d hp=%d loot=%lld avg_reward=%lld best_depth=%d actions=%d dead=%d\n",
        game->room_count, unexplored, cleared, failed, game->gold, game->hp,
        loot, average, best_depth, game->history_count, dead_flag);
}
