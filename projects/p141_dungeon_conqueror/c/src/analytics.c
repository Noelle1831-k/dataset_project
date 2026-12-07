#include "app.h"

static int compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

static int median_of(int values[], int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void cmd_stats(Game *game) {
    if (!game->inited) {
        emit_err("NO_INIT");
        return;
    }
    Entity *monsters[MAX_ENTITIES];
    int total_monsters = sorted_entities(game, 'M', 1, monsters);
    int treasures = count_alive(game, 'T');
    int total_hp = 0;
    int total_atk = 0;
    int hps[MAX_ENTITIES];
    long long threat_total = 0;
    long long maximum_threat = 0;
    for (int i = 0; i < total_monsters; i += 1) {
        Entity *monster = monsters[i];
        total_hp += monster->hp;
        total_atk += monster->atk;
        hps[i] = monster->hp;
        long long score = threat_score(monster);
        threat_total += score;
        if (score > maximum_threat) {
            maximum_threat = score;
        }
    }
    int average_hp = total_monsters > 0 ? total_hp / total_monsters : 0;
    printf("STATE turn=%d hero_hp=%d hero_max=%d atk=%d px=%d py=%d gold=%d kills=%d\n",
           game->turns, game->hero_hp, game->hero_max, game->hero_atk,
           game->pos_x, game->pos_y, game->gold, game->kills);
    printf("STATS monsters=%d treasures=%d total_hp=%d total_atk=%d threat=%lld "
           "avg_hp=%d median_hp=%d max_threat=%lld\n",
           total_monsters, treasures, total_hp, total_atk, threat_total,
           average_hp, median_of(hps, total_monsters), maximum_threat);
    printf("END STATS\n");
}
