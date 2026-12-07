#include "app.h"

int active_matches(const World *w, int zone, int min_threat, Monster *out) {
    int count = 0;
    for (int i = 0; i < w->count; i++) {
        Monster mon = w->roster[i];
        if (mon.status != STATUS_ACTIVE) {
            continue;
        }
        if (zone != 0 && mon.zone != zone) {
            continue;
        }
        if (mon.threat < min_threat) {
            continue;
        }
        out[count] = mon;
        count += 1;
    }
    return count;
}

int query_cmp(const void *left, const void *right) {
    const Monster *a = (const Monster *)left;
    const Monster *b = (const Monster *)right;
    if (a->threat != b->threat) {
        return b->threat - a->threat;
    }
    if (a->hp != b->hp) {
        return a->hp - b->hp;
    }
    if (a->id != b->id) {
        return a->id - b->id;
    }
    return 0;
}

void sort_query_rows(Monster *rows, int count) {
    qsort(rows, (size_t)count, sizeof(Monster), query_cmp);
}

void handle_query(World *w, char **tokens, int ntok) {
    long long args[2];
    if (!parse_args(tokens, ntok, 2, args)) {
        print_err("ARGS");
        return;
    }
    long long zone = args[0];
    long long min_threat = args[1];
    if (!in_range(zone, 0, 9)) {
        print_err("RANGE");
        return;
    }
    if (!in_range(min_threat, 0, 5)) {
        print_err("RANGE");
        return;
    }

    Monster rows[MAX_CAPACITY];
    int count = active_matches(w, (int)zone, (int)min_threat, rows);
    sort_query_rows(rows, count);
    printf("COUNT %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("M %d %d %d %d %d\n", rows[i].id, rows[i].zone, rows[i].threat, rows[i].hp,
               rows[i].reward);
    }
}

int hunted_roster(const World *w, Monster *out) {
    int count = 0;
    for (int i = 0; i < w->count; i++) {
        if (w->roster[i].status == STATUS_HUNTED) {
            out[count] = w->roster[i];
            count += 1;
        }
    }
    return count;
}
