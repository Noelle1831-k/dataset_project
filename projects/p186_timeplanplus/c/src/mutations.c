#include "app.h"

static const char *FIELD_NAMES[5] = {"prio", "deadline", "start", "dur", "done"};
static const int FIELD_LOWS[5] = {1, 0, 0, 1, 0};
static const int FIELD_HIGHS[5] = {5, 100000, 100000, 100000, 100000};

static void fail(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

void do_add(AppState *state, const TokenList *args, char *out, size_t cap) {
    if (args->count != 6) {
        fail(out, cap, "BAD_ARGS");
        return;
    }
    char id[NAME_LEN];
    const char *code = check_id(args->tokens[1], id);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    int values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; index += 1) {
        code = check_bounded(args->tokens[index + 2], FIELD_LOWS[index],
                             FIELD_HIGHS[index], &values[index]);
        if (code != NULL) {
            fail(out, cap, code);
            return;
        }
    }
    if (find_task(state, id) != NULL) {
        fail(out, cap, "DUP_ID");
        return;
    }
    for (int index = 0; index < MAX_TASKS; index += 1) {
        if (!state->tasks[index].used) {
            Task *task = &state->tasks[index];
            memset(task, 0, sizeof(Task));
            memcpy(task->id, id, strlen(id) + 1);
            task->prio = values[0];
            task->deadline = values[1];
            task->start = values[2];
            task->dur = values[3];
            task->done = 0;
            task->used = 1;
            snprintf(out, cap, "OK ADD %s %d %d %d %d", id, values[0],
                     values[1], values[2], values[3]);
            return;
        }
    }
    fail(out, cap, "CAPACITY");
}

void do_upd(AppState *state, const TokenList *args, char *out, size_t cap) {
    if (args->count != 4) {
        fail(out, cap, "BAD_ARGS");
        return;
    }
    char id[NAME_LEN];
    const char *code = check_id(args->tokens[1], id);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    Task *task = find_task(state, id);
    if (task == NULL) {
        fail(out, cap, "NO_ID");
        return;
    }
    int field = -1;
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(args->tokens[2], FIELD_NAMES[index]) == 0) {
            field = index;
        }
    }
    if (field < 0) {
        fail(out, cap, "BAD_FIELD");
        return;
    }
    int high = FIELD_HIGHS[field];
    if (field == 4) {
        high = task->dur;
    }
    int value = 0;
    code = check_bounded(args->tokens[3], FIELD_LOWS[field], high, &value);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    if (field == 3 && value < task->done) {
        fail(out, cap, "BAD_RANGE");
        return;
    }
    if (field == 0) {
        task->prio = value;
    } else if (field == 1) {
        task->deadline = value;
    } else if (field == 2) {
        task->start = value;
    } else if (field == 3) {
        task->dur = value;
    } else {
        task->done = value;
    }
    snprintf(out, cap, "OK UPD %s %s %d", id, FIELD_NAMES[field], value);
}

void do_del(AppState *state, const TokenList *args, char *out, size_t cap) {
    if (args->count != 2) {
        fail(out, cap, "BAD_ARGS");
        return;
    }
    char id[NAME_LEN];
    const char *code = check_id(args->tokens[1], id);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    if (find_task(state, id) == NULL) {
        fail(out, cap, "NO_ID");
        return;
    }
    for (int index = 0; index < MAX_TASKS; index += 1) {
        if (state->tasks[index].used && strcmp(state->tasks[index].id, id) == 0) {
            memset(&state->tasks[index], 0, sizeof(Task));
            snprintf(out, cap, "OK DEL %s", id);
            return;
        }
    }
    fail(out, cap, "NO_ID");
}

void do_log(AppState *state, const TokenList *args, char *out, size_t cap) {
    if (args->count != 3) {
        fail(out, cap, "BAD_ARGS");
        return;
    }
    char id[NAME_LEN];
    const char *code = check_id(args->tokens[1], id);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    int minutes = 0;
    code = check_bounded(args->tokens[2], 1, 100000, &minutes);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    Task *task = find_task(state, id);
    if (task == NULL) {
        fail(out, cap, "NO_ID");
        return;
    }
    if (task->done >= task->dur) {
        fail(out, cap, "ALREADY_DONE");
        return;
    }
    task->done += minutes;
    if (task->done > task->dur) {
        task->done = task->dur;
    }
    snprintf(out, cap, "OK LOG %s %d %d %s", id, task->done, task->dur,
             task_is_done(task) ? "DONE" : "OPEN");
}

void do_habit(AppState *state, const TokenList *args, char *out, size_t cap) {
    if (args->count != 3) {
        fail(out, cap, "BAD_ARGS");
        return;
    }
    char name[NAME_LEN];
    const char *code = check_id(args->tokens[1], name);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    int delta = 0;
    code = check_bounded(args->tokens[2], -1000, 1000, &delta);
    if (code != NULL) {
        fail(out, cap, code);
        return;
    }
    if (delta == 0) {
        fail(out, cap, "BAD_RANGE");
        return;
    }
    Habit *entry = habit_entry(state, name);
    if (entry == NULL) {
        fail(out, cap, "CAPACITY");
        return;
    }
    entry->count += delta;
    if (entry->count < 0) {
        entry->count = 0;
    }
    if (delta > 0) {
        entry->streak += 1;
        if (entry->streak > entry->best) {
            entry->best = entry->streak;
        }
    } else {
        entry->streak = 0;
    }
    snprintf(out, cap, "OK HABIT %s %d %d %d", name, entry->count,
             entry->streak, entry->best);
}
