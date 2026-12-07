#include "app.h"

int active_count(Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->heroes[i].active) {
            total += 1;
        }
    }
    return total;
}

long long score_total(Store *store) {
    long long total = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->heroes[i].active) {
            total += store->heroes[i].score;
        }
    }
    return total;
}

void report_stats(Store *store, char *output, size_t capacity) {
    long long power_total = 0;
    long long total_score = 0;
    int count = 0;
    int best_index = -1;
    for (int i = 0; i < store->count; i += 1) {
        Hero *hero = &store->heroes[i];
        if (!hero->active) {
            continue;
        }
        count += 1;
        power_total += hero->power;
        total_score += hero->score;
        if (best_index < 0) {
            best_index = i;
        } else {
            Hero *best = &store->heroes[best_index];
            if (hero->score > best->score ||
                (hero->score == best->score && strcmp(hero->id, best->id) < 0)) {
                best_index = i;
            }
        }
    }
    long long average = count > 0 ? power_total / count : 0;
    char best_id[MAX_TOKEN + 1];
    snprintf(best_id, sizeof(best_id), "NONE");
    long long best_score = 0;
    if (best_index >= 0) {
        snprintf(best_id, sizeof(best_id), "%s", store->heroes[best_index].id);
        best_score = store->heroes[best_index].score;
    }
    appendf(output, capacity, "STATS %d %lld %lld %lld %s %lld",
            count, power_total, average, total_score, best_id, best_score);
}
