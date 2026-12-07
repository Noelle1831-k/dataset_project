#include "app.h"

static int set_field(Leg *leg, const char *field, const char *token) {
    int value = 0;
    const char *word = NULL;
    if (strcmp(field, "name") == 0) {
        word = parse_name(token);
        if (word == NULL) {
            return 0;
        }
        copy_text(leg->name, sizeof(leg->name), word);
        return 1;
    }
    if (strcmp(field, "mode") == 0) {
        word = parse_mode(token);
        if (word == NULL) {
            return 0;
        }
        copy_text(leg->mode, sizeof(leg->mode), word);
        return 1;
    }
    if (strcmp(field, "start") == 0) {
        if (!parse_int(token, 0, START_LIMIT, &value)) {
            return 0;
        }
        leg->start = value;
        return 1;
    }
    if (strcmp(field, "end") == 0) {
        if (!parse_int(token, 0, START_LIMIT, &value)) {
            return 0;
        }
        leg->end = value;
        return 1;
    }
    if (strcmp(field, "dist") == 0) {
        if (!parse_int(token, 1, DIST_LIMIT, &value)) {
            return 0;
        }
        leg->dist = value;
        return 1;
    }
    if (!parse_int(token, 0, COST_LIMIT, &value)) {
        return 0;
    }
    leg->cost = value;
    return 1;
}

int add_leg(Store *st, const char *id, const char *name, const char *mode,
            int start, int end, int dist, int cost) {
    Leg leg;
    HistoryEntry entry;
    if (store_find(st, id) >= 0) {
        return app_error_code("DUP");
    }
    if (st->count >= MAX_ROUTES) {
        return app_error_code("CAP");
    }
    if (end <= start) {
        return app_error_code("ARG");
    }
    memset(&leg, 0, sizeof(leg));
    copy_text(leg.id, sizeof(leg.id), id);
    copy_text(leg.name, sizeof(leg.name), name);
    copy_text(leg.mode, sizeof(leg.mode), mode);
    leg.start = start;
    leg.end = end;
    leg.dist = dist;
    leg.cost = cost;
    leg.seq = -1;
    if (!store_insert(st, &leg)) {
        return 0;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.kind, sizeof(entry.kind), "add");
    copy_text(entry.id, sizeof(entry.id), id);
    store_record(st, &entry);
    printf("OK ADDED %s %d\n", id, st->count);
    return 1;
}

int update_leg(Store *st, const char *id, const char *field, const char *token) {
    Leg *leg = store_need(st, id);
    Leg probe;
    Leg before;
    HistoryEntry entry;
    if (leg == NULL) {
        return 0;
    }
    probe = *leg;
    if (!set_field(&probe, field, token)) {
        return 0;
    }
    if (probe.end <= probe.start) {
        return app_error_code("ARG");
    }
    before = *leg;
    if (!set_field(leg, field, token)) {
        return 0;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.kind, sizeof(entry.kind), "update");
    copy_text(entry.id, sizeof(entry.id), id);
    copy_text(entry.field, sizeof(entry.field), field);
    entry.snapshot = before;
    store_record(st, &entry);
    printf("OK UPDATED %s %s %d\n", id, field, st->count);
    return 1;
}

int delete_leg(Store *st, const char *id) {
    Leg *leg = store_need(st, id);
    Leg snapshot;
    HistoryEntry entry;
    if (leg == NULL) {
        return 0;
    }
    snapshot = *leg;
    if (!store_remove(st, id)) {
        return 0;
    }
    memset(&entry, 0, sizeof(entry));
    copy_text(entry.kind, sizeof(entry.kind), "del");
    copy_text(entry.id, sizeof(entry.id), id);
    entry.snapshot = snapshot;
    store_record(st, &entry);
    printf("OK DELETED %s %d\n", id, st->count);
    return 1;
}
