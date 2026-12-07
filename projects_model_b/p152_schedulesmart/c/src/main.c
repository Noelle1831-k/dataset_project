#include "common.h"

static bool valid_mode(const char *mode)
{
    return strcmp(mode, "priority") == 0 || strcmp(mode, "deadline") == 0 ||
           strcmp(mode, "duration") == 0 || strcmp(mode, "id") == 0;
}

static void dispatch(Engine *engine, const Args *args, Lines *lines, bool *stop)
{
    if (strcmp(args->command, "EXIT") == 0 || strcmp(args->command, "QUIT") == 0) {
        if (args->count != 0) {
            lines_add(lines, "ERR BAD_ARG");
        } else {
            *stop = true;
        }
        return;
    }
    if (strcmp(args->command, "REGISTER") == 0) {
        ops_register(engine, args, lines);
        return;
    }
    if (strcmp(args->command, "UPDATE") == 0) {
        ops_update(engine, args, lines);
        return;
    }
    if (strcmp(args->command, "REMOVE") == 0) {
        ops_remove(engine, args, lines);
        return;
    }
    if (strcmp(args->command, "ROLLBACK") == 0) {
        ops_rollback(engine, args, lines);
        return;
    }
    if (strcmp(args->command, "INSPECT") == 0) {
        Task *task;
        char rendered[192];
        if (!only_keys(args, (const char *const[]){ "id" }, 1) || args->count != 1) {
            lines_add(lines, "ERR BAD_ARG");
            return;
        }
        task = reg_get(&engine->registry, args_get(args, "id"));
        if (task == NULL) {
            lines_add(lines, "ERR NOT_FOUND");
            return;
        }
        dom_render_task(task, rendered, sizeof(rendered));
        {
            char row[240];
            snprintf(row, sizeof(row), "TASK %s", rendered);
            lines_add(lines, row);
        }
        return;
    }
    if (strcmp(args->command, "REPORT") == 0) {
        Stats stats;
        char rendered[256];
        int count;
        const Task *tasks;
        if (args->count != 0) {
            lines_add(lines, "ERR BAD_ARG");
            return;
        }
        tasks = reg_items(&engine->registry, &count);
        met_summarize(tasks, count, &stats);
        met_render(&stats, rendered, sizeof(rendered));
        lines_add(lines, rendered);
        return;
    }
    if (strcmp(args->command, "FILTER") == 0) {
        static const char *const allowed[] = {
            "min_priority", "max_deadline", "sort", "limit"
        };
        int64_t min_priority;
        int64_t max_deadline;
        int64_t limit;
        const char *mode = args_get(args, "sort");
        if (!only_keys(args, allowed, 4)) {
            lines_add(lines, "ERR BAD_ARG");
            return;
        }
        if (mode == NULL) {
            mode = "priority";
        }
        if (!decode_int(args, "min_priority", false, 0, 0, 100, &min_priority) ||
            !decode_int(args, "max_deadline", false, 1000000, 0, 1000000,
                        &max_deadline) ||
            !decode_int(args, "limit", false, 1000000, 0, 1000000, &limit) ||
            !valid_mode(mode)) {
            lines_add(lines, "ERR BAD_ARG");
            return;
        }
        srch_filter(&engine->registry, min_priority, max_deadline, mode, limit, lines);
        return;
    }
    if (strcmp(args->command, "SCHEDULE") == 0) {
        static const char *const allowed[] = { "start", "days", "capacity" };
        int64_t start;
        int64_t days;
        int64_t capacity;
        if (!only_keys(args, allowed, 3) || args->count != 3) {
            lines_add(lines, "ERR BAD_ARG");
            return;
        }
        if (!decode_int(args, "start", true, 0, 0, 1000000, &start) ||
            !decode_int(args, "days", true, 0, 1, 3650, &days) ||
            !decode_int(args, "capacity", true, 0, 1, 100000, &capacity)) {
            lines_add(lines, "ERR BAD_ARG");
            return;
        }
        srch_schedule(&engine->registry, start, days, capacity, lines);
        return;
    }
    lines_add(lines, "ERR BAD_CMD");
}

int main(void)
{
    Engine engine;
    char input[4096];
    bool finished = false;

    ops_init(&engine);
    while (!finished && fgets(input, sizeof(input), stdin) != NULL) {
        Args args;
        char error[16];
        Lines lines;
        int index;
        bool blank = true;
        for (index = 0; input[index] != '\0'; ++index) {
            if (!isspace((unsigned char)input[index])) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        if (!lex_line(input, &args, error, sizeof(error))) {
            printf("ERR %s\n", error);
            continue;
        }
        lines_init(&lines);
        dispatch(&engine, &args, &lines, &finished);
        for (index = 0; index < lines.count; ++index) {
            printf("%s\n", lines.items[index]);
        }
        lines_free(&lines);
    }
    ops_free(&engine);
    return 0;
}
