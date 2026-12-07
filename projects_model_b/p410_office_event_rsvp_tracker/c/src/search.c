#include "common.h"

static int compare_names(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

static int compare_rows(const void *left, const void *right) {
    const LeaderRow *a = (const LeaderRow *)left;
    const LeaderRow *b = (const LeaderRow *)right;
    if (a->yes != b->yes) {
        return a->yes > b->yes ? -1 : 1;
    }
    if (a->fill_bp != b->fill_bp) {
        return a->fill_bp > b->fill_bp ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(Registry *registry, const char *id, const char *status,
                       char names[][ID_SIZE], int *count) {
    Event *event = reg_find(registry, id);
    if (event == NULL) {
        *count = 0;
        return ST_NOT_FOUND;
    }
    int found = 0;
    for (int index = 0; index < event->n; index++) {
        if (strcmp(dom_status_name(event->guests[index].status), status) == 0) {
            snprintf(names[found++], ID_SIZE, "%s", event->guests[index].guest);
        }
    }
    qsort(names, (size_t)found, sizeof(names[0]), compare_names);
    *count = found;
    return ST_OK;
}

void srch_leaderboard(Registry *registry, LeaderRow *rows, int *count) {
    int total = 0;
    for (int index = 0; index < registry->n; index++) {
        Event *event = &registry->events[index];
        rows[total].yes = dom_yes_count(event);
        rows[total].fill_bp = dom_rate_bp(rows[total].yes, event->capacity);
        snprintf(rows[total].id, ID_SIZE, "%s", event->id);
        total++;
    }
    qsort(rows, (size_t)total, sizeof(LeaderRow), compare_rows);
    *count = total;
}
