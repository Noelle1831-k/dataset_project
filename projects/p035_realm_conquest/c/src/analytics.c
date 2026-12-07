#include "app.h"

static int compare_troops(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_stats(Store *store, char **args, int argc) {
    (void)args;
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc != 0) {
        print_err("ARG");
        return;
    }
    int owners[] = {0, 0, 0};
    int troops = 0;
    int gold = 0;
    int defense = 0;
    int troop_values[MAX_REALMS];
    Realm *best = NULL;
    int best_score = -1;
    for (int i = 0; i < store->count; i += 1) {
        Realm *realm = &store->realms[i];
        if (realm->owner >= 0 && realm->owner < 3) {
            owners[realm->owner] += 1;
        }
        troops += realm->troops;
        gold += realm->gold;
        defense += realm->defense;
        troop_values[i] = realm->troops;
        int current = score_of(realm);
        if (current > best_score || (best != NULL && current == best_score && realm->rid < best->rid)) {
            best = realm;
            best_score = current;
        }
    }
    int count = store->count;
    int mean = count > 0 ? troops / count : 0;
    qsort(troop_values, (size_t)count, sizeof(int), compare_troops);
    int median = count > 0 ? troop_values[(count - 1) / 2] : 0;
    int best_id = best != NULL ? best->rid : 0;
    int best_value = best_score > 0 ? best_score : 0;
    printf("STATS %d %d %d %d %d %d %d %d %d %d %d %d\n",
           store->turn, count, owners[1], owners[2], owners[0], troops,
           gold, defense, mean, median, best_id, best_value);
}
