#include "app.h"

#include <stdlib.h>
#include <string.h>

static int compare_seq_ptr(const void *left, const void *right) {
    const Shot *a = *(const Shot *const *)left;
    const Shot *b = *(const Shot *const *)right;
    if (a->seq < b->seq) {
        return -1;
    }
    if (a->seq > b->seq) {
        return 1;
    }
    return 0;
}

int analytics_collect(const Store *store, PlayerAgg *out, int max_players) {
    int count = 0;
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        const Shot *shot = &store->shots[index];
        if (shot->used) {
            int found = -1;
            int scan = 0;
            while (scan < count) {
                if (strcmp(out[scan].player, shot->player) == 0) {
                    found = scan;
                    break;
                }
                scan += 1;
            }
            if (found < 0 && count < max_players) {
                memset(&out[count], 0, sizeof(out[count]));
                strncpy(out[count].player, shot->player, APP_MAX_NAME - 1);
                found = count;
                count += 1;
            }
            if (found >= 0) {
                out[found].attempts += 1;
                if (shot->made == 1) {
                    out[found].made += 1;
                    out[found].points += points_for_type(shot->type);
                }
            }
        }
        index += 1;
    }
    index = 0;
    while (index < count) {
        if (out[index].attempts > 0) {
            out[index].acc_bp = (out[index].made * 10000) / out[index].attempts;
        }
        index += 1;
    }
    return count;
}

int analytics_scope_stats(const Store *store, const char *scope, ShotStats *out) {
    const Shot *selected[APP_MAX_SHOTS];
    int count = 0;
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        const Shot *shot = &store->shots[index];
        if (shot->used && (strcmp(scope, "*") == 0 || strcmp(scope, shot->player) == 0)) {
            selected[count] = shot;
            count += 1;
        }
        index += 1;
    }
    if (strcmp(scope, "*") != 0 && count == 0) {
        return 0;
    }
    memset(out, 0, sizeof(*out));
    index = 0;
    while (index < count) {
        const Shot *shot = selected[index];
        int zone = zone_index(shot->distance);
        out->attempts += 1;
        out->distance_sum += shot->distance;
        out->zones[zone][0] += 1;
        if (shot->made == 1) {
            out->made += 1;
            out->points += points_for_type(shot->type);
            out->zones[zone][1] += 1;
        }
        index += 1;
    }
    qsort(selected, (size_t)count, sizeof(selected[0]), compare_seq_ptr);
    int current = 0;
    index = 0;
    while (index < count) {
        if (selected[index]->made == 1) {
            current += 1;
            if (current > out->streak) {
                out->streak = current;
            }
        } else {
            current = 0;
        }
        index += 1;
    }
    if (out->attempts > 0) {
        out->acc_bp = (out->made * 10000) / out->attempts;
        out->avg_dist_x100 = (out->distance_sum * 100) / out->attempts;
    }
    return 1;
}

void analytics_print(const char *scope, const ShotStats *stats) {
    const char *names[4] = {"PAINT", "MID", "LONG", "DEEP"};
    printf("STATS %s attempts=%d made=%d points=%d acc_bp=%d avg_dist_x100=%d streak=%d\n",
           scope, stats->attempts, stats->made, stats->points, stats->acc_bp,
           stats->avg_dist_x100, stats->streak);
    int index = 0;
    while (index < 4) {
        printf("ZONE %s %d %d\n", names[index], stats->zones[index][0], stats->zones[index][1]);
        index += 1;
    }
    int best = -1;
    int best_made = -1;
    int best_attempts = -1;
    index = 0;
    while (index < 4) {
        int made = stats->zones[index][1];
        int attempts = stats->zones[index][0];
        if (made > best_made || (made == best_made && attempts > best_attempts)) {
            best = index;
            best_made = made;
            best_attempts = attempts;
        }
        index += 1;
    }
    if (stats->attempts == 0) {
        printf("HOT NONE\n");
    } else {
        printf("HOT %s\n", names[best]);
    }
}
