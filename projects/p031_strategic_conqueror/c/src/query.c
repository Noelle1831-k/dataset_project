#include "app.h"

void do_state(World *w, Tokens *t, char *out) {
    if (t->n != 2) {
        strcpy(out, "ERR ARGS");
        return;
    }
    Territory *rec = w_find(w, t->tok[1]);
    if (rec == NULL) {
        strcpy(out, "ERR NO_ID");
        return;
    }
    snprintf(out, OUT_LEN, "STATE %s %s %s %d %d %d",
             t->tok[1], rec->owner, rec->terrain, rec->troops, rec->gold, rec->power);
}

void do_query(World *w, Tokens *t, char *out) {
    if (t->n != 2) {
        strcpy(out, "ERR ARGS");
        return;
    }
    int count = 0;
    int troops = 0;
    int gold = 0;
    int i = 0;
    while (i < w->count) {
        if (strcmp(w->items[i].owner, t->tok[1]) == 0) {
            count += 1;
            troops += w->items[i].troops;
            gold += w->items[i].gold;
        }
        i += 1;
    }
    if (count == 0) {
        strcpy(out, "ERR NO_ID");
        return;
    }
    snprintf(out, OUT_LEN, "QUERY %s %d %d %d", t->tok[1], count, troops, gold);
}

bool owned_by(const Territory *rec, const char *owner) {
    return strcmp(rec->owner, owner) == 0;
}

int territory_total_power(const Territory *rec) {
    return (rec->troops * terrain_mul(rec->terrain)) / 100;
}
