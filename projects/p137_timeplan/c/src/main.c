#include "app.h"

static int task_arguments(char tokens[][TOKEN_LEN], int count, int *task_id,
                          int *deadline, int *duration, int *priority) {
    if (count != 5) {
        return 0;
    }
    if (!parse_int(tokens[1], task_id) || !valid_id(*task_id)) {
        return 0;
    }
    if (!parse_int(tokens[2], deadline) || *deadline < 0) {
        return 0;
    }
    if (!parse_int(tokens[3], duration) || *duration < 1 || *duration > 1440) {
        return 0;
    }
    if (!parse_int(tokens[4], priority) || *priority < 1 || *priority > 10) {
        return 0;
    }
    return 1;
}

static int single_id(char tokens[][TOKEN_LEN], int count, int *task_id) {
    if (count != 2) {
        return 0;
    }
    return parse_int(tokens[1], task_id) && valid_id(*task_id);
}

void schedule_rows(const Store *store, int horizon, Rows *rows) {
    Task ordered[MAX_TASKS];
    char buffer[LINE_LEN];
    int total = schedule_order(store, ordered);
    int cursor = 0;
    int scheduled = 0;
    int index = 0;
    while (index < total) {
        const Task *task = &ordered[index];
        int finish = cursor + task->duration;
        if (finish > horizon) {
            snprintf(buffer, LINE_LEN, "SKIP %d WINDOW", task->id);
            rows_add(rows, buffer);
            index += 1;
            continue;
        }
        if (finish > task->deadline) {
            snprintf(buffer, LINE_LEN, "SKIP %d DEADLINE", task->id);
            rows_add(rows, buffer);
            index += 1;
            continue;
        }
        snprintf(buffer, LINE_LEN, "SCHED %d %d %d", task->id, cursor, finish);
        rows_add(rows, buffer);
        cursor = finish;
        scheduled += 1;
        index += 1;
    }
    snprintf(buffer, LINE_LEN, "END %d", scheduled);
    rows_add(rows, buffer);
}

void dispatch(Store *store, char tokens[][TOKEN_LEN], int count, Rows *rows) {
    char command[TOKEN_LEN];
    char mode[TOKEN_LEN];
    char buffer[LINE_LEN];
    int task_id = 0;
    int deadline = 0;
    int duration = 0;
    int priority = 0;
    upper_copy(tokens[0], command);
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0) {
        if (!task_arguments(tokens, count, &task_id, &deadline, &duration, &priority)) {
            rows_add(rows, "ERR ARG");
            return;
        }
        if (strcmp(command, "ADD") == 0) {
            const char *error = add_task(store, task_id, deadline, duration, priority);
            if (error != NULL) {
                snprintf(buffer, LINE_LEN, "ERR %s", error);
                rows_add(rows, buffer);
                return;
            }
            snprintf(buffer, LINE_LEN, "OK ADD %d", task_id);
        } else {
            const char *error = update_task(store, task_id, deadline, duration, priority);
            if (error != NULL) {
                snprintf(buffer, LINE_LEN, "ERR %s", error);
                rows_add(rows, buffer);
                return;
            }
            snprintf(buffer, LINE_LEN, "OK UPD %d", task_id);
        }
        rows_add(rows, buffer);
        return;
    }
    if (strcmp(command, "DELETE") == 0 || strcmp(command, "COMPLETE") == 0) {
        if (!single_id(tokens, count, &task_id)) {
            rows_add(rows, "ERR ARG");
            return;
        }
        const char *error = strcmp(command, "DELETE") == 0
            ? delete_task(store, task_id) : complete_task(store, task_id);
        if (error != NULL) {
            snprintf(buffer, LINE_LEN, "ERR %s", error);
            rows_add(rows, buffer);
            return;
        }
        snprintf(buffer, LINE_LEN, "OK %s %d",
            strcmp(command, "DELETE") == 0 ? "DEL" : "COMP", task_id);
        rows_add(rows, buffer);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count > 2) {
            rows_add(rows, "ERR SYNTAX");
            return;
        }
        int undo_count = 1;
        if (count == 2) {
            if (!parse_int(tokens[1], &undo_count) || undo_count < 1 || undo_count > 100) {
                rows_add(rows, "ERR ARG");
                return;
            }
        }
        if (!undo_actions(store, undo_count)) {
            rows_add(rows, "ERR NO_HISTORY");
            return;
        }
        snprintf(buffer, LINE_LEN, "OK UNDO %d", undo_count);
        rows_add(rows, buffer);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        int low = 0;
        int high = 0;
        if (count < 2 || !valid_mode(tokens[1])) {
            rows_add(rows, "ERR ARG");
            return;
        }
        if (!parse_range(tokens, count, &low, &high)) {
            rows_add(rows, "ERR ARG");
            return;
        }
        lower_copy(tokens[1], mode);
        list_rows(store, mode, low, high, rows);
        return;
    }
    if (strcmp(command, "SCHEDULE") == 0) {
        if (count != 2) {
            rows_add(rows, "ERR SYNTAX");
            return;
        }
        int horizon = 0;
        if (!parse_int(tokens[1], &horizon) || horizon < 0) {
            rows_add(rows, "ERR ARG");
            return;
        }
        schedule_rows(store, horizon, rows);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count > 2) {
            rows_add(rows, "ERR SYNTAX");
            return;
        }
        int now = 0;
        if (count == 2) {
            if (!parse_int(tokens[1], &now) || now < 0) {
                rows_add(rows, "ERR ARG");
                return;
            }
        }
        stats_rows(store, now, rows);
        return;
    }
    rows_add(rows, "ERR SYNTAX");
}

int main(void) {
    Store store = {0};
    char line[INPUT_LEN];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    char command[TOKEN_LEN];
    while (fgets(line, INPUT_LEN, stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        upper_copy(tokens[0], command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        Rows rows;
        rows_init(&rows);
        dispatch(&store, tokens, count, &rows);
        int index = 0;
        while (index < rows.count) {
            puts(rows.lines[index]);
            index += 1;
        }
    }
    return 0;
}
