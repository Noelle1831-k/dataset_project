#include "app.h"

static int id_compare(const void *left, const void *right) {
    const char *a = (const char *)left;
    const char *b = (const char *)right;
    return strcmp(a, b);
}

int query_known_mode(const char *mode) {
    return strcmp(mode, "all") == 0 || strcmp(mode, "alive") == 0 ||
           strcmp(mode, "dead") == 0 || strcmp(mode, "hp") == 0;
}

static int fighter_matches(const Fighter *fighter, const char *mode,
                           long long low, long long high) {
    if (strcmp(mode, "alive") == 0) {
        return fighter->alive;
    }
    if (strcmp(mode, "dead") == 0) {
        return !fighter->alive;
    }
    if (strcmp(mode, "hp") == 0) {
        return fighter->hp >= low && fighter->hp <= high;
    }
    return 1;
}

void format_state(const Fighter *fighter, char *out) {
    const char *status = fighter->alive ? "alive" : "dead";
    snprintf(out, OUT_SIZE, "OK STATE %s %lld %lld %lld %lld %lld %lld %lld %s",
             fighter->fid, fighter->hp, fighter->max_hp, fighter->atk,
             fighter->defense, fighter->energy, fighter->score,
             fighter->kills, status);
}

void cmd_query(World *world, const char *mode, long long low, long long high,
               int has_range, char *out) {
    char hits[MAX_FIGHTERS][MAX_TOKEN];
    int count = 0;
    (void)has_range;
    for (int i = 0; i < world->count; i += 1) {
        Fighter *fighter = &world->fighters[i];
        if (!fighter_matches(fighter, mode, low, high)) {
            continue;
        }
        snprintf(hits[count], MAX_TOKEN, "%s", fighter->fid);
        count += 1;
    }
    qsort(hits, (size_t)count, sizeof(hits[0]), id_compare);
    if (count == 0) {
        snprintf(out, OUT_SIZE, "OK QUERY 0");
        return;
    }
    int used = snprintf(out, OUT_SIZE, "OK QUERY %d", count);
    for (int i = 0; i < count; i += 1) {
        if (used < OUT_SIZE) {
            used += snprintf(out + used, (size_t)(OUT_SIZE - used), " %s", hits[i]);
        }
    }
}
