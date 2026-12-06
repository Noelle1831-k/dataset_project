#include "app.h"

static bool better(const Exercise *left, const Exercise *right) {
    if (left->intensity != right->intensity) {
        return left->intensity > right->intensity;
    }
    if (left->cal != right->cal) {
        return left->cal > right->cal;
    }
    return strcmp(left->eid, right->eid) < 0;
}

static Exercise *pick_best(Exercise **pool, int pool_count, const char *muscle,
                           int remaining, Exercise **chosen, int chosen_count) {
    Exercise *best = NULL;
    for (int i = 0; i < pool_count; ++i) {
        Exercise *exercise = pool[i];
        if (strcmp(exercise->muscle, muscle) != 0 || exercise->duration > remaining) {
            continue;
        }
        bool used = false;
        for (int j = 0; j < chosen_count; ++j) {
            if (strcmp(chosen[j]->eid, exercise->eid) == 0) {
                used = true;
                break;
            }
        }
        if (used) {
            continue;
        }
        if (best == NULL || better(exercise, best)) {
            best = exercise;
        }
    }
    return best;
}

static bool parse_limit(const char *text, int *out) {
    if (text[0] == '\0') {
        return false;
    }
    int value = 0;
    for (int i = 0; text[i] != '\0'; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (value < 1 || value > 12) {
        return false;
    }
    *out = value;
    return true;
}

void cmd_plan(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 3) {
        lines_add(out, "ERR ARG");
        return;
    }
    User *user = find_user(state, args->tokens[1]);
    if (user == NULL) {
        lines_add(out, "ERR NOUSER");
        return;
    }
    int limit = 0;
    if (!parse_limit(args->tokens[2], &limit)) {
        lines_add(out, "ERR ARG");
        return;
    }
    Exercise *pool[MAX_EX];
    int pool_count = 0;
    for (int i = 0; i < state->exercise_count; ++i) {
        Exercise *exercise = &state->exercises[i];
        if (exercise->intensity > user->level + 1) {
            continue;
        }
        if (!has_equip(user, exercise->equip)) {
            continue;
        }
        pool[pool_count] = exercise;
        pool_count += 1;
    }
    Exercise *chosen[12];
    int chosen_count = 0;
    int remaining = user->max_duration;
    int calories = 0;
    while (chosen_count < limit) {
        bool added = false;
        for (int m = 0; m < MUSCLE_COUNT; ++m) {
            if (chosen_count >= limit) {
                break;
            }
            Exercise *best = pick_best(pool, pool_count, MUSCLE_NAMES[m], remaining,
                                       chosen, chosen_count);
            if (best == NULL) {
                continue;
            }
            chosen[chosen_count] = best;
            chosen_count += 1;
            remaining -= best->duration;
            calories += best->duration * best->cal;
            added = true;
        }
        if (!added) {
            break;
        }
    }
    if (chosen_count == 0) {
        lines_add(out, "ERR EMPTY");
        return;
    }
    int total = 0;
    for (int i = 0; i < chosen_count; ++i) {
        total += chosen[i]->duration;
    }
    char line[LINE_LEN];
    snprintf(line, LINE_LEN, "PLAN %s %d %d %d", user->uid, chosen_count, total, calories);
    lines_add(out, line);
    for (int i = 0; i < chosen_count; ++i) {
        Exercise *item = chosen[i];
        snprintf(line, LINE_LEN, "ITEM %d %s %s %d %d", i + 1, item->eid, item->muscle,
                 item->duration, item->duration * item->cal);
        lines_add(out, line);
    }
}
