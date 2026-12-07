#include "app.h"

static int cmp_id(const void *a, const void *b) {
    Territory *const *pa = (Territory *const *)a;
    Territory *const *pb = (Territory *const *)b;
    return strcmp((*pa)->id, (*pb)->id);
}

static int cmp_owner(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

void w_init(World *w) {
    w->count = 0;
    w->turn = 0;
}

void w_reset(World *w) {
    w->count = 0;
    w->turn = 0;
}

Territory *w_find(World *w, const char *id) {
    int i = 0;
    while (i < w->count) {
        if (strcmp(w->items[i].id, id) == 0) {
            return &w->items[i];
        }
        i += 1;
    }
    return NULL;
}

void w_put(World *w, const Territory *rec) {
    if (w->count >= MAX_TERRITORIES) {
        return;
    }
    w->items[w->count] = *rec;
    w->count += 1;
}

int w_count(const World *w) {
    return w->count;
}

int w_sorted(World *w, Territory **out) {
    int i = 0;
    while (i < w->count) {
        out[i] = &w->items[i];
        i += 1;
    }
    qsort(out, (size_t)w->count, sizeof(Territory *), cmp_id);
    return w->count;
}

int w_owners(World *w, char out[][NAME_LEN]) {
    int n = 0;
    int i = 0;
    while (i < w->count) {
        int found = 0;
        int k = 0;
        while (k < n) {
            if (strcmp(out[k], w->items[i].owner) == 0) {
                found = 1;
                break;
            }
            k += 1;
        }
        if (!found) {
            strncpy(out[n], w->items[i].owner, NAME_LEN - 1);
            out[n][NAME_LEN - 1] = '\0';
            n += 1;
        }
        i += 1;
    }
    qsort(out, (size_t)n, NAME_LEN, cmp_owner);
    return n;
}

void w_snapshot(World *dst, const World *src) {
    *dst = *src;
}

void w_restore(World *dst, const World *src) {
    dst->count = src->count;
    int i = 0;
    while (i < src->count) {
        dst->items[i] = src->items[i];
        i += 1;
    }
}

Territory make_record(const char *owner, const char *terrain, int troops, int gold, int turn) {
    Territory rec;
    memset(&rec, 0, sizeof(rec));
    strncpy(rec.owner, owner, NAME_LEN - 1);
    strncpy(rec.terrain, terrain, sizeof(rec.terrain) - 1);
    rec.troops = troops;
    rec.gold = gold;
    rec.power = 0;
    rec.turn = turn;
    recompute_power(&rec);
    return rec;
}

int compute_power(const Territory *rec) {
    int mul = terrain_mul(rec->terrain);
    if (mul < 0) {
        mul = 100;
    }
    return (rec->troops * mul) / 100;
}

void recompute_power(Territory *rec) {
    rec->power = compute_power(rec);
}
