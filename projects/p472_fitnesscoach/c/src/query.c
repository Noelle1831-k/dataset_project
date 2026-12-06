#include "app.h"

static bool matches(const Exercise *exercise, const char *muscle, const char *equip, int floor) {
    if (strcmp(muscle, "*") != 0 && strcmp(exercise->muscle, muscle) != 0) {
        return false;
    }
    if (strcmp(equip, "*") != 0 && strcmp(exercise->equip, equip) != 0) {
        return false;
    }
    return exercise->intensity >= floor;
}

static int compare_rows(const void *left, const void *right) {
    const Exercise *a = *(const Exercise *const *)left;
    const Exercise *b = *(const Exercise *const *)right;
    if (a->intensity != b->intensity) {
        return a->intensity > b->intensity ? -1 : 1;
    }
    if (a->cal != b->cal) {
        return a->cal > b->cal ? -1 : 1;
    }
    return strcmp(a->eid, b->eid);
}

void cmd_find(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 4) {
        lines_add(out, "ERR ARG");
        return;
    }
    if (strcmp(args->tokens[1], "*") != 0 && muscle_rank(args->tokens[1]) >= MUSCLE_COUNT) {
        lines_add(out, "ERR ARG");
        return;
    }
    if (strcmp(args->tokens[2], "*") != 0 && equip_index(args->tokens[2]) < 0) {
        lines_add(out, "ERR ARG");
        return;
    }
    int floor = 0;
    if (!parse_int(args->tokens[3], 1, 5, &floor)) {
        lines_add(out, "ERR ARG");
        return;
    }
    Exercise *rows[MAX_EX];
    int count = 0;
    for (int i = 0; i < state->exercise_count; ++i) {
        if (matches(&state->exercises[i], args->tokens[1], args->tokens[2], floor)) {
            rows[count] = &state->exercises[i];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Exercise *), compare_rows);
    char line[LINE_LEN];
    snprintf(line, LINE_LEN, "FIND %d", count);
    lines_add(out, line);
    for (int i = 0; i < count; ++i) {
        Exercise *item = rows[i];
        snprintf(line, LINE_LEN, "EX %s %s %s %s %d %d %d",
                 item->eid, item->name, item->muscle, item->equip,
                 item->duration, item->intensity, item->cal);
        lines_add(out, line);
    }
}
