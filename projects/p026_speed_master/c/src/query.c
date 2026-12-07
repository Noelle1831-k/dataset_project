#include "app.h"

void cmd_query(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    (void)stack;
    reply->count = 0;
    if (tokens->count != 2) {
        reply_line(reply, "ERR ARGS");
        return;
    }
    char cid[ID_MAX_LEN + 1];
    const char *err = parse_id_arg(tokens, 1, cid);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    Car *car = find_car(store, cid);
    if (car == NULL) {
        reply_line(reply, "ERR NO_CAR");
        return;
    }
    char best[32];
    if (car->best_ms < 0) {
        strcpy(best, "-");
    } else {
        snprintf(best, sizeof(best), "%lld", car->best_ms);
    }
    reply_format(reply,
                 "CAR %s top=%lld accel=%lld grip=%lld boosts=%lld laps=%lld best=%s",
                 cid, car->top, car->accel, car->grip, car->boosts, car->laps, best);
}

int track_entries(const Store *store, const char *tid, Entry *out, int cap) {
    int count = 0;
    for (int i = 0; i < store->lap_count; i += 1) {
        const Lap *lap = &store->laps[i];
        if (strcmp(lap->tid, tid) != 0) {
            continue;
        }
        int seen = -1;
        for (int j = 0; j < count; j += 1) {
            if (strcmp(out[j].cid, lap->cid) == 0) {
                seen = j;
                break;
            }
        }
        if (seen >= 0) {
            if (lap->ms < out[seen].ms) {
                out[seen].ms = lap->ms;
            }
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count].ms = lap->ms;
        strcpy(out[count].cid, lap->cid);
        count += 1;
    }
    return count;
}
