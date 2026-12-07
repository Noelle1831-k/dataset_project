#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void print_command_ok(const char *command, int tid) {
    printf("OK %s %d\n", command, tid);
}

static void execute(char **tokens, int count, Store *store, History *history) {
    Task snapshot[MAX_TASKS];
    int snapshot_count = 0;
    const char *code = NULL;
    if (strcmp(tokens[0], "ADD") == 0) {
        int tid = 0;
        int priority = 0;
        int duration = 0;
        int deadline = 0;
        if (count != 6) {
            print_error("SYNTAX");
            return;
        }
        if (!parse_int(tokens[1], 1, 1000000, &tid)) {
            print_error("ID");
            return;
        }
        if (!parse_int(tokens[3], 1, 5, &priority) ||
            !parse_int(tokens[4], 1, 600, &duration) ||
            !parse_int(tokens[5], 1, 100000, &deadline) ||
            !valid_name(tokens[2])) {
            print_error("ARG");
            return;
        }
        store_snapshot(store, snapshot, &snapshot_count);
        code = add_task(store, tid, tokens[2], priority, duration, deadline);
        if (code != NULL) {
            print_error(code);
            return;
        }
        history_record(history, snapshot, snapshot_count);
        print_command_ok("ADD", tid);
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        int tid = 0;
        int priority = 0;
        int duration = 0;
        int deadline = 0;
        if (count != 5) {
            print_error("SYNTAX");
            return;
        }
        if (!parse_int(tokens[1], 1, 1000000, &tid)) {
            print_error("ID");
            return;
        }
        if (!parse_int(tokens[2], 1, 5, &priority) ||
            !parse_int(tokens[3], 1, 600, &duration) ||
            !parse_int(tokens[4], 1, 100000, &deadline)) {
            print_error("ARG");
            return;
        }
        store_snapshot(store, snapshot, &snapshot_count);
        code = update_task(store, tid, priority, duration, deadline);
        if (code != NULL) {
            print_error(code);
            return;
        }
        history_record(history, snapshot, snapshot_count);
        print_command_ok("UPDATE", tid);
        return;
    }
    if (strcmp(tokens[0], "DONE") == 0) {
        int tid = 0;
        int actual = 0;
        if (count != 3) {
            print_error("SYNTAX");
            return;
        }
        if (!parse_int(tokens[1], 1, 1000000, &tid)) {
            print_error("ID");
            return;
        }
        if (!parse_int(tokens[2], 0, 1440, &actual)) {
            print_error("ARG");
            return;
        }
        store_snapshot(store, snapshot, &snapshot_count);
        code = done_task(store, tid, actual);
        if (code != NULL) {
            print_error(code);
            return;
        }
        history_record(history, snapshot, snapshot_count);
        printf("OK DONE %d %d\n", tid, actual);
        return;
    }
    if (strcmp(tokens[0], "DEL") == 0) {
        int tid = 0;
        if (count != 2) {
            print_error("SYNTAX");
            return;
        }
        if (!parse_int(tokens[1], 1, 1000000, &tid)) {
            print_error("ID");
            return;
        }
        store_snapshot(store, snapshot, &snapshot_count);
        code = delete_task(store, tid);
        if (code != NULL) {
            print_error(code);
            return;
        }
        history_record(history, snapshot, snapshot_count);
        print_command_ok("DEL", tid);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            print_error("SYNTAX");
            return;
        }
        if (!history_undo(history, store)) {
            print_error("EMPTY");
            return;
        }
        printf("OK UNDO\n");
        return;
    }
    if (strcmp(tokens[0], "LIST") == 0) {
        Task *selected[MAX_TASKS];
        int limit = 0;
        int selected_count = 0;
        int index = 0;
        if (count != 3) {
            print_error("SYNTAX");
            return;
        }
        if (!valid_mode(tokens[1]) || !parse_int(tokens[2], 1, 100, &limit)) {
            print_error("ARG");
            return;
        }
        selected_count = query_list(store, tokens[1], limit, selected);
        while (index < selected_count) {
            Task *task = selected[index];
            printf("TASK %d %s %d %d %d %s %d %d\n", task->tid, task->name,
                   task->priority, task->duration, task->deadline,
                   status_token(task->status), task->start, task->finish);
            index += 1;
        }
        printf("COUNT %d\n", selected_count);
        return;
    }
    if (strcmp(tokens[0], "SCHED") == 0) {
        ScheduleResult result;
        int start = 0;
        int index = 0;
        if (count != 2) {
            print_error("SYNTAX");
            return;
        }
        if (!parse_int(tokens[1], 0, 100000, &start)) {
            print_error("ARG");
            return;
        }
        store_snapshot(store, snapshot, &snapshot_count);
        schedule_tasks(store, start, &result);
        if (result.slot_count > 0) {
            history_record(history, snapshot, snapshot_count);
        }
        while (index < result.slot_count) {
            printf("SLOT %d %d %d\n", result.slots[index].tid,
                   result.slots[index].start, result.slots[index].finish);
            index += 1;
        }
        printf("SCHEDULED %d MISSED %d END %d\n", result.slot_count,
               result.missed, result.cursor);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            print_error("SYNTAX");
            return;
        }
        analytics_print_stats(store);
        return;
    }
    print_error("SYNTAX");
}

int main(void) {
    static Store store;
    static History history;
    char line[512];
    char *tokens[12];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, 12);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            print_error("SYNTAX");
            continue;
        }
        execute(tokens, count, &store, &history);
    }
    return 0;
}
