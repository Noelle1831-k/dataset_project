#include "app.h"

static int list_order(const void *left_raw, const void *right_raw) {
    const Routine *left = (const Routine *)left_raw;
    const Routine *right = (const Routine *)right_raw;
    if (left->priority != right->priority) {
        return right->priority - left->priority;
    }
    if (left->duration != right->duration) {
        return left->duration - right->duration;
    }
    return strcmp(left->rid, right->rid);
}

int list_lines(Store *store, char *out, int cap, Error *err) {
    int len = 0;
    out[0] = '\0';
    if (store->count == 0) {
        return append_str(out, cap, &len, "LIST EMPTY") > 0;
    }
    Routine records[MAX_ROUTINES];
    for (int i = 0; i < store->count; i += 1) {
        records[i] = store->items[i];
    }
    qsort(records, (size_t)store->count, sizeof(Routine), list_order);
    for (int i = 0; i < store->count; i += 1) {
        char line[256];
        const Routine *item = &records[i];
        snprintf(line, sizeof(line), "ITEM %s %s %d %d %d %d %d %d",
                 item->rid, item->name, item->duration, item->priority, item->energy,
                 item->ok, item->skip, item->streak);
        if (i > 0) {
            append_str(out, cap, &len, "\n");
        }
        append_str(out, cap, &len, line);
    }
    (void)err;
    return len > 0;
}

int cmd_search(Store *store, char **argv, int argc, char *out, int cap, Error *err) {
    if (!need_args(argc, 1, err)) {
        return 0;
    }
    if (strlen(argv[0]) > 32) {
        return set_error(err, "ERR ARGS");
    }
    int len = 0;
    int hits = 0;
    char ids[MAX_ROUTINES][17];
    out[0] = '\0';
    for (int i = 0; i < store->count; i += 1) {
        if (strstr(store->items[i].name, argv[0]) != NULL) {
            snprintf(ids[hits], sizeof(ids[hits]), "%s", store->items[i].rid);
            hits += 1;
        }
    }
    char head[32];
    snprintf(head, sizeof(head), "SEARCH %d", hits);
    append_str(out, cap, &len, head);
    for (int i = 0; i < hits; i += 1) {
        append_str(out, cap, &len, " ");
        append_str(out, cap, &len, ids[i]);
    }
    return 1;
}
