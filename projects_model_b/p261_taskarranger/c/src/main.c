#include "common.h"

static StatusCode handle_command(LexLine *line, OperationEngine *engine, bool *stop)
{
    static const char *register_keys[] = {
        "id", "title", "cat", "priority", "duration", "deadline"
    };
    static const char *update_keys[] = {"id", "key", "value"};
    static const char *remove_keys[] = {"id"};
    static const char *schedule_keys[] = {"capacity", "category"};
    static const char *filter_keys[] = {"category", "status", "minprio"};
    static const char *rollback_keys[] = {"steps"};
    Task *tasks[MAX_TASKS];
    size_t count = 0;
    StatusCode status;
    if (strcmp(line->command, "REGISTER") == 0) {
        status = lex_exact(line, register_keys, 6);
        return status == ST_OK ? ops_register(engine, line) : status;
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        status = lex_exact(line, update_keys, 3);
        return status == ST_OK ? ops_update(engine, line) : status;
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        status = lex_exact(line, remove_keys, 1);
        return status == ST_OK ? ops_remove(engine, line) : status;
    }
    if (strcmp(line->command, "SCHEDULE") == 0) {
        status = lex_permit(line, schedule_keys, 2);
        if (status != ST_OK) return status;
        status = lex_need(line, schedule_keys, 1);
        return status == ST_OK ? ops_schedule(engine, line) : status;
    }
    if (strcmp(line->command, "FILTER") == 0) {
        status = lex_permit(line, filter_keys, 3);
        if (status != ST_OK) return status;
        count = reg_task_list(engine->reg, tasks, MAX_TASKS);
        return srch_print_filter(tasks, count, line);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        status = lex_exact(line, NULL, 0);
        if (status != ST_OK) return status;
        count = reg_task_list(engine->reg, tasks, MAX_TASKS);
        met_print_report(tasks, count);
        return ST_OK;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        status = lex_exact(line, rollback_keys, 1);
        return status == ST_OK ? ops_rollback(engine, line) : status;
    }
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        status = lex_exact(line, NULL, 0);
        if (status == ST_OK) *stop = true;
        return status;
    }
    return ST_UNKNOWN_CMD;
}

int main(void)
{
    char buffer[1024];
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.reg = &registry;
    engine.journal = &journal;
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        LexLine line;
        StatusCode status;
        bool stop = false;
        status = lex_tokenize(buffer, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", st_error_name(status));
            continue;
        }
        if (line.blank) {
            continue;
        }
        status = handle_command(&line, &engine, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", st_error_name(status));
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
