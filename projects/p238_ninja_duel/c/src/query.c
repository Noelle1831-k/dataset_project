#include "app.h"

int query_living(Store *s, int duel, Ninja **pool) {
    int count = 0;
    for (int i = 0; i < s->count; i++) {
        Ninja *n = &s->items[i];
        if (n->duel == duel && n->hp > 0) {
            pool[count] = n;
            count += 1;
        }
    }
    return count;
}

void query_state(Store *s, char args[][TOKEN_MAX], int nargs, char *out) {
    Ninja *n = NULL;
    if (nargs != 1) {
        strcpy(out, "ERR ARGS");
        return;
    }
    n = store_find(s, args[0]);
    if (n == NULL) {
        strcpy(out, "ERR NO_NINJA");
        return;
    }
    snprintf(out, OUT_MAX, "STATE %s d%d %d %d %d %s %d %d %d",
             n->id, n->duel, n->hp, n->stamina, n->atk,
             STANCE_NAMES[n->stance], n->x, n->y, n->seq);
}
