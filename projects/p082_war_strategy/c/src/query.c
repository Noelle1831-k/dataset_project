#include "app.h"

void state_text(const Game *game, int tid, char *out) {
    if (!valid_tid(game, tid)) {
        error_line("BAD_TERRITORY", out);
        return;
    }
    const Territory *territory = &game->terr[tid - 1];
    sprintf(out, "STATE %d %d %d %d %d", tid, territory->owner, territory->garrison,
            territory->level, territory->value);
}

void owner_lines(const Game *game, int owner, char *out) {
    if (owner != 0 && owner != 1) {
        error_line("BAD_OWNER", out);
        return;
    }
    int used = 0;
    int count = 0;
    out[0] = '\0';
    for (int index = 1; index <= game->n; index += 1) {
        const Territory *territory = &game->terr[index - 1];
        if (territory->owner != owner) {
            continue;
        }
        used += sprintf(out + used, "T %d %d %d %d %d\n", index, territory->owner,
                        territory->garrison, territory->level, territory->value);
        count += 1;
    }
    sprintf(out + used, "COUNT %d", count);
}
