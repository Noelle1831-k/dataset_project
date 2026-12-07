#include "app.h"

void cmd_get(Store *store, const Tokens *args, Lines *out) {
    if (args->count < 1) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 1) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    const char *fid = args->items[0];
    if (!valid_id(fid)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    int index = store_find(store, fid);
    if (index < 0) {
        lines_push(out, "ERR NO_ID");
        return;
    }
    lines_pushf(out, "OK %s %lld %s", store->items[index].id,
                store->items[index].size, store->items[index].path);
}

void cmd_list(Store *store, const Tokens *args, Lines *out) {
    long long low = 0;
    long long high = 0;
    if (args->count < 2) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 2) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (!parse_size(args->items[0], &low) || !parse_size(args->items[1], &high)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (low > high) {
        lines_push(out, "ERR BAD_RANGE");
        return;
    }
    int total = store->count;
    Record *matched = NULL;
    if (total > 0) {
        matched = (Record *)malloc(sizeof(Record) * (size_t)total);
        if (matched == NULL) {
            lines_push(out, "ERR BAD_ARG");
            return;
        }
    }
    int count = 0;
    for (int i = 0; i < total; i += 1) {
        if (store->items[i].size >= low && store->items[i].size <= high) {
            matched[count] = store->items[i];
            count += 1;
        }
    }
    sort_records(matched, count);
    lines_pushf(out, "OK %d", count);
    for (int i = 0; i < count; i += 1) {
        lines_pushf(out, "%s %lld %s", matched[i].id, matched[i].size, matched[i].path);
    }
    free(matched);
}

void cmd_top(Store *store, const Tokens *args, Lines *out) {
    long long limit = 0;
    if (args->count < 1) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 1) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (!parse_count(args->items[0], &limit)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    cmd_top_lines(store, limit, out);
}
