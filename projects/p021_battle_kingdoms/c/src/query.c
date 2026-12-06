#include "app.h"

static char DETAIL[512];
static char LISTING[8192];

const char *query_detail(const Kingdom *kingdom) {
    snprintf(DETAIL, sizeof(DETAIL),
             "STATE %s %s %s %lld %lld %lld %lld %lld %lld %lld %lld %lld",
             kingdom->id, kingdom->name, kingdom->alive ? "YES" : "NO",
             kingdom->gold, kingdom->food, kingdom->wood, kingdom->army,
             kingdom->farms, kingdom->mines, kingdom->mills, kingdom->barracks,
             kingdom_score(kingdom));
    return DETAIL;
}

const char *query_state(const Store *store, const char *id, bool with_id) {
    if (with_id) {
        const Kingdom *kingdom = store_find_const(store, id);
        if (kingdom == NULL) {
            return "ERR NOTFOUND";
        }
        return query_detail(kingdom);
    }
    int offset = snprintf(LISTING, sizeof(LISTING), "LIST %d", store->count);
    for (int index = 0; index < store->count; index += 1) {
        offset += snprintf(LISTING + offset, sizeof(LISTING) - (size_t)offset, " %s",
                           store->items[index].id);
    }
    return LISTING;
}

ll query_terrain_count(const Store *store, const char *terrain) {
    ll count = 0;
    for (int index = 0; index < store->count; index += 1) {
        const Kingdom *kingdom = &store->items[index];
        if (kingdom->alive && strcmp(kingdom->terrain, terrain) == 0) {
            count += 1;
        }
    }
    return count;
}

bool query_richest(const Store *store, const char *key, ll *value, char *id_out) {
    bool found = false;
    ll best = 0;
    for (int index = 0; index < store->count; index += 1) {
        const Kingdom *kingdom = &store->items[index];
        if (!kingdom->alive) {
            continue;
        }
        ll current = kingdom->army;
        if (strcmp(key, "gold") == 0) {
            current = kingdom->gold;
        } else if (strcmp(key, "food") == 0) {
            current = kingdom->food;
        } else if (strcmp(key, "wood") == 0) {
            current = kingdom->wood;
        }
        if (!found || current > best) {
            found = true;
            best = current;
            strcpy(id_out, kingdom->id);
        }
    }
    *value = best;
    return found;
}
