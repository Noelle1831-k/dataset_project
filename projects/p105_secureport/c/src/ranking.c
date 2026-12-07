#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Port *a = (const Port *)left;
    const Port *b = (const Port *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->denied != b->denied) {
        return a->denied > b->denied ? -1 : 1;
    }
    if (a->port != b->port) {
        return a->port < b->port ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int ranked_ports(const Registry *store, Port *out) {
    int index = 0;
    while (index < store->count) {
        out[index] = store->ports[index];
        index += 1;
    }
    qsort(out, (size_t)store->count, sizeof(Port), compare_rank);
    return store->count;
}

void format_rank(int position, const Port *item, char *out, size_t size) {
    snprintf(out, size, "%d %s %lld %s %s %lld %lld", position, item->id,
             item->port, item->proto, item->action, item->score, item->denied);
}

void top_ports(const Registry *store, char *args[], int nargs,
               Response *response) {
    if (nargs != 1) {
        response_push(response, "ERR ARG");
        return;
    }
    long long limit = 0;
    if (!parse_int(args[0], &limit)) {
        response_push(response, "ERR INT");
        return;
    }
    if (limit < 0 || limit > SP_MAX_TOP) {
        response_push(response, "ERR RANGE");
        return;
    }
    Port items[SP_MAX_PORTS];
    int total = ranked_ports(store, items);
    int take = (int)limit;
    if (take > total) {
        take = total;
    }
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "TOP %d", take);
    response_push(response, line);
    int index = 0;
    while (index < take) {
        format_rank(index + 1, &items[index], line, sizeof(line));
        response_push(response, line);
        index += 1;
    }
}
