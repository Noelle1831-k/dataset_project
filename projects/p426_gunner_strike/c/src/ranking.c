#include "app.h"

int enemy_less(const Enemy *left, const Enemy *right)
{
    int left_alive = left->alive ? 0 : 1;
    int right_alive = right->alive ? 0 : 1;
    if (left_alive != right_alive) {
        return left_alive < right_alive ? -1 : 1;
    }
    if (left->reward != right->reward) {
        return left->reward > right->reward ? -1 : 1;
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    if (strcmp(left->id, right->id) < 0) {
        return -1;
    }
    if (strcmp(left->id, right->id) > 0) {
        return 1;
    }
    return 0;
}

static int compare_qsort(const void *pa, const void *pb)
{
    const Enemy *left = (const Enemy *) pa;
    const Enemy *right = (const Enemy *) pb;
    return enemy_less(left, right);
}

void ordered_enemies(const Game *game, Enemy *out, int *count)
{
    int index = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        out[index] = game->enemies[index];
    }
    *count = game->enemy_count;
    qsort(out, (size_t) *count, sizeof(Enemy), compare_qsort);
}

void cmd_rank(const Game *game, char **args, int argc, char *out, int cap)
{
    Enemy sorted[MAX_ENEMIES];
    Enemy kept[MAX_ENEMIES];
    char *mode = NULL;
    int total = 0;
    int kept_count = 0;
    int limit = 0;
    int index = 0;
    size_t used = 0;
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    if (argc < 1) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    mode = args[0];
    if (strcmp(mode, "top") == 0) {
        if (argc != 2) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        if (!parse_int(args[1], &limit) || limit < 1 || limit > 12) {
            snprintf(out, cap, "ERR RANGE");
            return;
        }
    } else {
        if (argc != 1) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        if (strcmp(mode, "all") != 0 && strcmp(mode, "alive") != 0
            && strcmp(mode, "dead") != 0) {
            snprintf(out, cap, "ERR MODE");
            return;
        }
    }
    ordered_enemies(game, sorted, &total);
    for (index = 0; index < total; index += 1) {
        const Enemy *record = &sorted[index];
        int wanted = 0;
        if (strcmp(mode, "top") == 0) {
            if (kept_count >= limit) {
                break;
            }
            wanted = 1;
        } else if (strcmp(mode, "all") == 0) {
            wanted = 1;
        } else if (strcmp(mode, "alive") == 0 && record->alive) {
            wanted = 1;
        } else if (strcmp(mode, "dead") == 0 && !record->alive) {
            wanted = 1;
        }
        if (wanted) {
            kept[kept_count] = *record;
            kept_count += 1;
        }
    }
    used = (size_t) snprintf(out, cap, "RANK %d", kept_count);
    for (index = 0; index < kept_count; index += 1) {
        const Enemy *record = &kept[index];
        int flag = record->alive ? 1 : 0;
        used += (size_t) snprintf(out + used, cap - (int) used,
                                  "\n%d %s %d %d %d",
                                  index + 1, record->id, record->hp,
                                  record->reward, flag);
    }
}
