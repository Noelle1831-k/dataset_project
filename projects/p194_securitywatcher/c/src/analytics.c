#include "app.h"

void do_health(Store *store, char **args, int argc, OutBuf *out) {
    char line[OUT_CAP];
    Tally tally;
    Item *rows[OUT_MAX];
    (void)args;
    if (argc != 0) {
        out_push(out, "ERR ARGS");
        return;
    }
    store_counts(store, &tally);
    int active = store_active(store, rows, OUT_MAX);
    int total = store_count(store);
    int total_obs = 0;
    for (int i = 0; i < total; i += 1) {
        total_obs += store->items[i]->obs;
    }
    int avg_risk = 0;
    int max_risk = 0;
    if (active > 0) {
        int risk_sum = 0;
        for (int i = 0; i < active; i += 1) {
            risk_sum += rows[i]->risk;
            if (rows[i]->risk > max_risk) {
                max_risk = rows[i]->risk;
            }
        }
        avg_risk = risk_sum / active;
    }
    int health = 100 - avg_risk - 2 * tally.quarantined_count;
    if (health < 0) {
        health = 0;
    }
    snprintf(line, OUT_CAP, "OK HEALTH %d %d %d %d %d %d %d %d", total,
             tally.open_count, tally.quarantined_count, tally.removed_count,
             total_obs, avg_risk, max_risk, health);
    out_push(out, line);
}
