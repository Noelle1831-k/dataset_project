#include "app.h"

/* Aggregate statistics with integer mean, median and fastest-lap scan. */

static bool driver_before(const Driver *a, const Driver *b) {
    if (a->best_total != b->best_total) {
        return a->best_total < b->best_total;
    }
    return strcmp(a->id, b->id) < 0;
}

static int collect_completed(const Garage *garage, const Driver **rows) {
    int count = 0;
    for (int i = 0; i < garage->state.count; i += 1) {
        const Driver *drv = &garage->state.drivers[i];
        if (drv->runs <= 0 || drv->best_total < 0) {
            continue;
        }
        int pos = count;
        while (pos > 0 && driver_before(drv, rows[pos - 1])) {
            rows[pos] = rows[pos - 1];
            pos -= 1;
        }
        rows[pos] = drv;
        count += 1;
    }
    return count;
}

void do_stats(const Garage *garage, const Tokens *tokens, Buffer *out) {
    if (tokens->count != 1) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    int runs = 0;
    int boost = 0;
    for (int i = 0; i < garage->state.count; i += 1) {
        runs += garage->state.drivers[i].runs;
        boost += garage->state.drivers[i].boost;
    }
    const Driver *completed[MAX_DRIVERS];
    int count = collect_completed(garage, completed);
    int total_ms = 0;
    for (int i = 0; i < count; i += 1) {
        total_ms += completed[i]->best_total;
    }
    int mean = 0;
    int median = 0;
    const char *fastest = "-";
    int fastest_lap = 0;
    if (count > 0) {
        mean = total_ms / count;
        int mid = count / 2;
        if (count % 2 == 1) {
            median = completed[mid]->best_total;
        } else {
            median = (completed[mid - 1]->best_total +
                      completed[mid]->best_total) / 2;
        }
        fastest = completed[0]->id;
        fastest_lap = completed[0]->best_lap;
        for (int i = 0; i < count; i += 1) {
            const Driver *drv = completed[i];
            if (drv->best_lap >= 0 && drv->best_lap < fastest_lap) {
                fastest_lap = drv->best_lap;
            }
        }
    }
    buf_addf(out,
             "STATS drivers=%d completed=%d runs=%d mean=%d median=%d "
             "fastest=%s fastest_lap=%d boost=%d",
             garage->state.count, count, runs, mean, median, fastest,
             fastest_lap, boost);
}
