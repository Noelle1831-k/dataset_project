#include "app.h"

int compare_views(const void *left, const void *right) {
    const RankView *a = (const RankView *)left;
    const RankView *b = (const RankView *)right;
    if (a->load != b->load) {
        return a->load > b->load ? -1 : 1;
    }
    if (a->remaining != b->remaining) {
        return a->remaining < b->remaining ? -1 : 1;
    }
    if (a->id == b->id) {
        return 0;
    }
    return a->id < b->id ? -1 : 1;
}

int employee_views(const Store *state, RankView *views) {
    int count = 0;
    for (int index = 0; index < state->emp_count; index++) {
        const Employee *emp = &state->emps[index];
        long long load = emp_load(state, emp->id);
        views[count].id = emp->id;
        strncpy(views[count].name, emp->name, TOKEN_SIZE - 1);
        views[count].name[TOKEN_SIZE - 1] = '\0';
        views[count].load = load;
        views[count].remaining = (long long)emp->capacity - load;
        count++;
    }
    return count;
}

int rank_employees(const Store *state, RankView *views) {
    int count = employee_views(state, views);
    qsort(views, (size_t)count, sizeof(RankView), compare_views);
    return count;
}

void cmd_top(const Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    if (count != 1) {
        response_error(response, "SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_int(args[0], 1, 100000, &limit)) {
        response_error(response, "ARG");
        return;
    }
    RankView views[MAX_EMPLOYEES];
    int ranked = rank_employees(state, views);
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "TOP %d", limit);
    response_add(response, line);
    int printed = 0;
    for (int i = 0; i < ranked; i++) {
        if (printed >= limit) {
            break;
        }
        printed++;
        snprintf(
            line,
            sizeof(line),
            "%d %d %s %lld %lld",
            printed,
            views[i].id,
            views[i].name,
            views[i].load,
            views[i].remaining
        );
        response_add(response, line);
    }
    snprintf(line, sizeof(line), "END %d", printed);
    response_add(response, line);
}
