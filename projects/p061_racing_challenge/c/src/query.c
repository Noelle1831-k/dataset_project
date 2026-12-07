#include "app.h"

/* Read-only driver inspection command. */

void do_query(const Garage *garage, const Tokens *tokens, Buffer *out) {
    char did[24];
    if (tokens->count != 2) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(tokens->items[1], 16, did, sizeof(did))) {
        buf_add(out, "ERR BAD_ID");
        return;
    }
    int idx = store_find(garage, did);
    if (idx < 0) {
        buf_add(out, "ERR NOT_FOUND");
        return;
    }
    const Driver *drv = &garage->state.drivers[idx];
    buf_addf(out, "DRIVER %s %s %d %d %d %d %d %d %d", drv->id, drv->vehicle,
             drv->skill, drv->consistency, drv->boost, drv->runs,
             drv->best_total, drv->best_lap, drv->clean_laps);
}
