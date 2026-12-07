#include "app.h"

static void apply_add(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1],
                      int argc, Outcome *out)
{
    if (argc != 5) {
        outcome_err(out, "ARG");
        return;
    }
    if (!is_word(args[0]) || !is_word(args[1]) || !is_word(args[2])) {
        outcome_err(out, "ARG");
        return;
    }
    int deadline = 0;
    int estimate = 0;
    if (!parse_nonneg(args[3], &deadline) || !parse_positive(args[4], &estimate)) {
        outcome_err(out, "ARG");
        return;
    }
    if (estimate > 100000) {
        outcome_err(out, "ARG");
        return;
    }
    if (store_has(store, args[0])) {
        outcome_err(out, "DUP");
        return;
    }
    Task task;
    task_init(&task, args[0], args[1], args[2], deadline, estimate);
    if (!store_insert(store, &task)) {
        outcome_err(out, "ARG");
        return;
    }
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK ADD %s", args[0]);
    outcome_ok(out, line);
}

static void apply_log(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1],
                      int argc, Outcome *out)
{
    if (argc != 2) {
        outcome_err(out, "ARG");
        return;
    }
    int minutes = 0;
    if (!is_word(args[0]) || !parse_positive(args[1], &minutes)) {
        outcome_err(out, "ARG");
        return;
    }
    if (minutes > 100000) {
        outcome_err(out, "ARG");
        return;
    }
    if (!store_has(store, args[0])) {
        outcome_err(out, "NOENT");
        return;
    }
    Task *task = store_find(store, args[0]);
    if (task == NULL) {
        outcome_err(out, "CMD");
        out->keep_frame = true;
        return;
    }
    if (task_finished(task)) {
        outcome_err(out, "STATE");
        return;
    }
    task->spent += minutes;
    if (strcmp(task->status, STATUS_OPEN) == 0) {
        strncpy(task->status, STATUS_ACTIVE, sizeof(task->status) - 1);
        task->status[sizeof(task->status) - 1] = '\0';
    }
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK LOG %s %d", args[0], task->spent);
    outcome_ok(out, line);
}

static void apply_done(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1],
                       int argc, Outcome *out)
{
    if (argc != 2) {
        outcome_err(out, "ARG");
        return;
    }
    int day = 0;
    if (!is_word(args[0]) || !parse_nonneg(args[1], &day)) {
        outcome_err(out, "ARG");
        return;
    }
    if (!store_has(store, args[0])) {
        outcome_err(out, "NOENT");
        return;
    }
    Task *task = store_find(store, args[0]);
    if (task == NULL) {
        outcome_err(out, "CMD");
        out->keep_frame = true;
        return;
    }
    if (task_finished(task)) {
        outcome_err(out, "STATE");
        return;
    }
    strncpy(task->status, STATUS_DONE, sizeof(task->status) - 1);
    task->status[sizeof(task->status) - 1] = '\0';
    task->done_day = day;
    int late = task_overdue(task) ? 1 : 0;
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK DONE %s %d", args[0], late);
    outcome_ok(out, line);
}

static void apply_del(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1],
                      int argc, Outcome *out)
{
    if (argc != 1 || !is_word(args[0])) {
        outcome_err(out, "ARG");
        return;
    }
    if (!store_has(store, args[0])) {
        outcome_err(out, "NOENT");
        return;
    }
    int removed = store_remove(store, args[0]);
    if (removed < 0) {
        outcome_err(out, "CMD");
        out->keep_frame = true;
        return;
    }
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK DEL %s", args[0]);
    outcome_ok(out, line);
}

void apply_mutation(Store *store, const char *verb,
                    char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
                    Outcome *out)
{
    if (strcmp(verb, "ADD") == 0) {
        apply_add(store, args, argc, out);
        return;
    }
    if (strcmp(verb, "LOG") == 0) {
        apply_log(store, args, argc, out);
        return;
    }
    if (strcmp(verb, "DONE") == 0) {
        apply_done(store, args, argc, out);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        apply_del(store, args, argc, out);
        return;
    }
    outcome_err(out, "CMD");
}
