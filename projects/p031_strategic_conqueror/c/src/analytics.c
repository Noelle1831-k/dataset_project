#include "app.h"

void compute_totals(World *w, Totals *out) {
    char names[MAX_TERRITORIES][NAME_LEN];
    out->count = w->count;
    out->owners = w_owners(w, names);
    out->troops = 0;
    out->gold = 0;
    out->power = 0;
    int i = 0;
    while (i < w->count) {
        out->troops += w->items[i].troops;
        out->gold += w->items[i].gold;
        out->power += w->items[i].power;
        i += 1;
    }
}

void do_stats(World *w, char *out) {
    Totals sums;
    compute_totals(w, &sums);
    snprintf(out, OUT_LEN, "STATS %d %d %d %d %d",
             sums.count, sums.owners, sums.troops, sums.gold, sums.power);
    Territory *tops[3];
    int n = top_territories(w, tops, 3);
    int i = 0;
    while (i < n) {
        int off = (int)strlen(out);
        snprintf(out + off, (size_t)(OUT_LEN - off), "\nTOP %d %s %d", i + 1, tops[i]->id, tops[i]->power);
        i += 1;
    }
}

int average_power(World *w) {
    int count = w->count;
    if (count == 0) {
        return 0;
    }
    int total = 0;
    int i = 0;
    while (i < w->count) {
        total += w->items[i].power;
        i += 1;
    }
    return total / count;
}

void report_owner(World *w, const char *owner, int *out) {
    int owned = 0;
    int power = 0;
    int i = 0;
    while (i < w->count) {
        if (strcmp(w->items[i].owner, owner) == 0) {
            owned += 1;
            power += w->items[i].power;
        }
        i += 1;
    }
    char best[NAME_LEN];
    int best_total = strongest_owner(w, best);
    int share = 0;
    if (best_total > 0) {
        share = (power * 100) / best_total;
    }
    out[0] = owned;
    out[1] = power;
    out[2] = share;
}
