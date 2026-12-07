#include "app.h"

static void record_line(const Sku *sku, char *out) {
    snprintf(out, OUT_SIZE,
             "SKU %s onhand=%lld avg_cost=%lld sold=%lld revenue=%lld stockouts=%lld "
             "demand=%lld",
             sku->name, sku->on_hand, sku->avg_cost, sku->sold, sku->revenue,
             sku->stockouts, sku->demand);
}

void cmd_query(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    Sku *sku = NULL;
    if (count != 2) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!valid_sku(tokens[1])) {
        strcpy(out, ERR_SKU);
        return;
    }
    if (!state->ready) {
        strcpy(out, ERR_STATE);
        return;
    }
    sku = find_sku(state, tokens[1]);
    if (sku == NULL) {
        strcpy(out, ERR_NOENT);
        return;
    }
    record_line(sku, out);
}
