#include "app.h"

int rating(const ClassRec *rec) {
    return rec->power * 100 + rec->synergy * 10 - rec->cost;
}

int role_bonus(int distinct) {
    if (distinct >= 4) { return 150; }
    if (distinct == 3) { return 80; }
    if (distinct == 2) { return 30; }
    return 0;
}

static int precedes(const ClassRec *left, const ClassRec *right) {
    int a = rating(left);
    int b = rating(right);
    if (a != b) { return a > b; }
    return strcmp(left->id, right->id) < 0;
}

void top_records(const Store *store, int argc, char **argv, char *out, int cap) {
    if (argc != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_int(argv[1], 1, 15, &limit)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    int order[MAX_CLASSES];
    for (int index = 0; index < store->count; index += 1) {
        order[index] = index;
    }
    for (int index = 1; index < store->count; index += 1) {
        int key = order[index];
        int scan = index - 1;
        while (scan >= 0 && precedes(&store->items[key], &store->items[order[scan]])) {
            order[scan + 1] = order[scan];
            scan -= 1;
        }
        order[scan + 1] = key;
    }
    int shown = limit < store->count ? limit : store->count;
    if (shown == 0) {
        snprintf(out, (size_t)cap, "TOP NONE");
        return;
    }
    int used = snprintf(out, (size_t)cap, "TOP %d", shown);
    for (int index = 0; index < shown; index += 1) {
        const ClassRec *rec = &store->items[order[index]];
        if (used < cap) {
            used += snprintf(out + used, (size_t)(cap - used), " %s:%d",
                             rec->id, rating(rec));
        }
    }
}

void best_party(const Store *store, int argc, char **argv, char *out, int cap) {
    if (argc != 3) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int budget = 0;
    int size = 0;
    if (!parse_int(argv[1], 0, 1000000000, &budget) ||
        !parse_int(argv[2], 1, 15, &size)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    int n = store->count;
    if (size > n) {
        snprintf(out, (size_t)cap, "PARTY NONE");
        return;
    }
    int found = 0;
    int best_score = 0;
    int best_cost = 0;
    char best_ids[512];
    best_ids[0] = '\0';
    unsigned int total_masks = 1u << n;
    for (unsigned int mask = 0; mask < total_masks; mask += 1) {
        unsigned int bits = mask;
        int count = 0;
        while (bits != 0) {
            count += (int)(bits & 1u);
            bits >>= 1;
        }
        if (count != size) { continue; }
        int power = 0;
        int cost = 0;
        int synergy = 0;
        int distinct = 0;
        const char *roles[4];
        char ids[512];
        ids[0] = '\0';
        for (int index = 0; index < n; index += 1) {
            if ((mask & (1u << index)) == 0) { continue; }
            const ClassRec *rec = &store->items[index];
            power += rec->power;
            cost += rec->cost;
            synergy += rec->synergy;
            int seen = 0;
            for (int slot = 0; slot < distinct; slot += 1) {
                if (strcmp(roles[slot], rec->role) == 0) { seen = 1; }
            }
            if (!seen) { roles[distinct] = rec->role; distinct += 1; }
            if (ids[0] != '\0') { strcat(ids, ","); }
            strcat(ids, rec->id);
        }
        if (cost > budget) { continue; }
        int score = power + synergy + role_bonus(distinct);
        int better = !found || score > best_score ||
            (score == best_score && cost < best_cost) ||
            (score == best_score && cost == best_cost && strcmp(ids, best_ids) < 0);
        if (better) {
            found = 1;
            best_score = score;
            best_cost = cost;
            strcpy(best_ids, ids);
        }
    }
    if (!found) {
        snprintf(out, (size_t)cap, "PARTY NONE");
        return;
    }
    snprintf(out, (size_t)cap, "PARTY %d %d %s", best_score, best_cost, best_ids);
}
