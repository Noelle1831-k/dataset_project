#include "app.h"

static const char *STATUS_NAMES[] = {"ready", "racing", "finished", "retired"};

const char *status_name(const Vehicle *vehicle) {
    int code = vehicle->status;
    if (code < 0 || code >= 4) {
        return "unknown";
    }
    return STATUS_NAMES[code];
}

int is_active(const Vehicle *vehicle) {
    return vehicle->status == RACING || vehicle->status == READY;
}

int progress_of(const Vehicle *vehicle, int cap) {
    long long value = 0;
    if (cap <= 0) {
        return 0;
    }
    value = (long long)vehicle->done * 10000 / cap;
    if (value > 10000) {
        return 10000;
    }
    return (int)value;
}

void describe(const Vehicle *vehicle, char *buf, size_t cap) {
    snprintf(buf, cap, "VEH %s %s %d %d %d %d %d %d %s",
             vehicle->vid, vehicle->name, vehicle->power, vehicle->mass,
             vehicle->tire, vehicle->damage, vehicle->done,
             vehicle->total_ms, status_name(vehicle));
}

int do_query(Store *store, const Tokens *tokens, Out *out) {
    int index = 0;
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 2, 2)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    if (!parse_word(tokens->word[1], MAX_ID)) {
        out_line(out, ERR_ID);
        return 0;
    }
    index = store_find(store, tokens->word[1]);
    if (index < 0) {
        out_line(out, ERR_NOENT);
        return 0;
    }
    describe(&store->vehicles[index], buf, sizeof(buf));
    out_line(out, buf);
    return 0;
}

int list_ready(const Store *store, Out *out) {
    int i = 0;
    int total = 0;
    while (i < store->count) {
        if (store->vehicles[i].status == READY) {
            out_line(out, store->vehicles[i].vid);
            total += 1;
        }
        i += 1;
    }
    return total;
}

int retired_count(const Store *store) {
    int i = 0;
    int total = 0;
    while (i < store->count) {
        if (store->vehicles[i].status == RETIRED) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
