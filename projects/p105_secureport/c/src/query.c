#include "app.h"

static int compare_port(const void *left, const void *right) {
    const Port *a = (const Port *)left;
    const Port *b = (const Port *)right;
    if (a->port != b->port) {
        return a->port < b->port ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int ordered_ports(const Registry *store, Port *out) {
    int index = 0;
    while (index < store->count) {
        out[index] = store->ports[index];
        index += 1;
    }
    qsort(out, (size_t)store->count, sizeof(Port), compare_port);
    return store->count;
}

bool action_matches(const Port *item, const char *action) {
    if (strcmp(action, "ALL") == 0) {
        return true;
    }
    return strcmp(item->action, action) == 0;
}

void format_record(const Port *item, char *out, size_t size) {
    snprintf(out, size, "%s %lld %s %s %lld %lld %lld", item->id, item->port,
             item->proto, item->action, item->score, item->hits, item->denied);
}

void list_ports(const Registry *store, char *args[], int nargs,
                Response *response) {
    if (nargs > 1) {
        response_push(response, "ERR ARG");
        return;
    }
    const char *action = "ALL";
    if (nargs == 1) {
        action = args[0];
    }
    if (strcmp(action, "ALL") != 0 && !valid_action(action)) {
        response_push(response, "ERR ACTION");
        return;
    }
    Port items[SP_MAX_PORTS];
    int total = ordered_ports(store, items);
    int matched = 0;
    int index = 0;
    while (index < total) {
        if (action_matches(&items[index], action)) {
            matched += 1;
        }
        index += 1;
    }
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "LIST %d", matched);
    response_push(response, line);
    index = 0;
    while (index < total) {
        if (action_matches(&items[index], action)) {
            format_record(&items[index], line, sizeof(line));
            response_push(response, line);
        }
        index += 1;
    }
}

void range_scan(const Registry *store, char *args[], int nargs,
                Response *response) {
    if (nargs < 2 || nargs > 3) {
        response_push(response, "ERR ARG");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(args[0], &low) || !parse_int(args[1], &high)) {
        response_push(response, "ERR INT");
        return;
    }
    if (low < SP_PORT_MIN || high > SP_PORT_MAX || low > high) {
        response_push(response, "ERR RANGE");
        return;
    }
    const char *action = "ALL";
    if (nargs == 3) {
        action = args[2];
        if (!valid_action(action)) {
            response_push(response, "ERR ACTION");
            return;
        }
    }
    Port items[SP_MAX_PORTS];
    int total = ordered_ports(store, items);
    int matched = 0;
    int index = 0;
    while (index < total) {
        const Port *item = &items[index];
        if (item->port >= low && item->port <= high &&
            action_matches(item, action)) {
            matched += 1;
        }
        index += 1;
    }
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "SCAN %d", matched);
    response_push(response, line);
    index = 0;
    while (index < total) {
        const Port *item = &items[index];
        if (item->port < low || item->port > high) {
            index += 1;
            continue;
        }
        if (action_matches(item, action)) {
            format_record(item, line, sizeof(line));
            response_push(response, line);
        }
        index += 1;
    }
}
