#include "app.h"

void athlete_line(const Athlete *athlete, char *out, int cap) {
    snprintf(out, (size_t)cap, "ATHLETE %d %s %s %d %d %d", athlete->id,
             athlete->name, athlete->role, athlete->cost, athlete->skill,
             athlete->matches);
}

static int id_compare(const void *left, const void *right) {
    const Athlete *a = (const Athlete *)left;
    const Athlete *b = (const Athlete *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void list_lines(const State *state, char **args, int argc, char *out,
                int cap) {
    if (argc > 1) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    const char *role = NULL;
    if (argc == 1) {
        if (!is_role(args[0])) {
            out_append(out, cap, "ERR ROLE");
            return;
        }
        role = args[0];
    }
    Athlete ordered[CAPACITY];
    for (int index = 0; index < state->roster_count; index += 1) {
        ordered[index] = state->roster[index];
    }
    qsort(ordered, (size_t)state->roster_count, sizeof(Athlete), id_compare);
    int shown = 0;
    for (int index = 0; index < state->roster_count; index += 1) {
        if (role != NULL && strcmp(ordered[index].role, role) != 0) {
            continue;
        }
        out_append(out, cap, "ATHLETE %d %s %s %d %d %d", ordered[index].id,
                   ordered[index].name, ordered[index].role, ordered[index].cost,
                   ordered[index].skill, ordered[index].matches);
        shown += 1;
    }
    out_append(out, cap, "END %d", shown);
}

void show_lines(const State *state, char **args, int argc, char *out,
                int cap) {
    if (argc != 1) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int aid = 0;
    if (!parse_bounded(args[0], 1, 9999, &aid)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    for (int index = 0; index < state->roster_count; index += 1) {
        if (state->roster[index].id == aid) {
            char line[128];
            athlete_line(&state->roster[index], line, 128);
            out_append(out, cap, "%s", line);
            return;
        }
    }
    out_append(out, cap, "ERR NO_ID");
}
