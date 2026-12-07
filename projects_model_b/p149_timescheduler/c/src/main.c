#include "common.h"

static void lower_word(char *text) {
    while (*text != '\0') {
        *text = (char)tolower((unsigned char)*text);
        text++;
    }
}

static StatusCode execute_command(char **tokens, int count, Registry *registry,
                                  Journal *journal, Buf *out) {
    StatusCode status = ST_OK;
    int arguments = count - 1;
    if (strcmp(tokens[0], "REGISTER") == 0) {
        char id[ID_CAP];
        char title[ID_CAP];
        int64_t priority = 0;
        int64_t duration = 0;
        Task task;
        if (arguments != 4) {
            return ST_SYNTAX;
        }
        status = lex_id(tokens[1], id);
        if (status != ST_OK) {
            return status;
        }
        status = lex_title(tokens[2], title);
        if (status != ST_OK) {
            return status;
        }
        status = lex_integer(tokens[3], PRIORITY_MIN, PRIORITY_MAX, &priority);
        if (status != ST_OK) {
            return status;
        }
        status = lex_integer(tokens[4], DURATION_MIN, DURATION_MAX, &duration);
        if (status != ST_OK) {
            return status;
        }
        dom_make_task(&task, id, title, priority, duration);
        status = ops_register(registry, journal, &task);
        if (status == ST_OK) {
            printf("OK REGISTERED %s\n", task.id);
        }
        return status;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        char id[ID_CAP];
        char value[ID_CAP];
        if (arguments != 3) {
            return ST_SYNTAX;
        }
        status = lex_id(tokens[1], id);
        if (status != ST_OK) {
            return status;
        }
        lower_word(tokens[2]);
        if (strcmp(tokens[2], "title") == 0) {
            status = lex_title(tokens[3], value);
            if (status != ST_OK) {
                return status;
            }
            status = ops_update_text(registry, journal, id, "title", value);
        } else if (strcmp(tokens[2], "priority") == 0) {
            int64_t number = 0;
            status = lex_integer(tokens[3], PRIORITY_MIN, PRIORITY_MAX, &number);
            if (status != ST_OK) {
                return status;
            }
            status = ops_update_number(registry, journal, id, "priority", number);
        } else if (strcmp(tokens[2], "duration") == 0) {
            int64_t number = 0;
            status = lex_integer(tokens[3], DURATION_MIN, DURATION_MAX, &number);
            if (status != ST_OK) {
                return status;
            }
            status = ops_update_number(registry, journal, id, "duration", number);
        } else if (strcmp(tokens[2], "status") == 0) {
            TaskStatus task_status = STATUS_PENDING;
            status = lex_status(tokens[3], &task_status);
            if (status != ST_OK) {
                return status;
            }
            status = ops_update_text(registry, journal, id, "status", dom_status_text(task_status));
        } else {
            return ST_FIELD;
        }
        if (status == ST_OK) {
            printf("OK UPDATED %s %s\n", id, tokens[2]);
        }
        return status;
    }
    if (strcmp(tokens[0], "SCHEDULE") == 0) {
        char id[ID_CAP];
        int64_t start = 0;
        Task *task = NULL;
        if (arguments != 2) {
            return ST_SYNTAX;
        }
        status = lex_id(tokens[1], id);
        if (status != ST_OK) {
            return status;
        }
        status = lex_integer(tokens[2], 0, DAY_MINUTES - 1, &start);
        if (status != ST_OK) {
            return status;
        }
        status = ops_schedule(registry, journal, id, start);
        if (status != ST_OK) {
            return status;
        }
        task = reg_find(registry, id);
        if (task == NULL) {
            return ST_INTERNAL;
        }
        printf("OK SCHEDULED %s %" PRId64 " %" PRId64 "\n", task->id, task->start, dom_end(task));
        return ST_OK;
    }
    if (strcmp(tokens[0], "REMOVE") == 0) {
        char id[ID_CAP];
        if (arguments != 1) {
            return ST_SYNTAX;
        }
        status = lex_id(tokens[1], id);
        if (status != ST_OK) {
            return status;
        }
        status = ops_remove(registry, journal, id);
        if (status == ST_OK) {
            printf("OK REMOVED %s\n", id);
        }
        return status;
    }
    if (strcmp(tokens[0], "ROLLBACK") == 0) {
        int64_t amount = 0;
        if (arguments != 1) {
            return ST_SYNTAX;
        }
        status = lex_integer(tokens[1], 1, 100, &amount);
        if (status != ST_OK) {
            return status;
        }
        status = ops_rollback(registry, journal, amount);
        if (status == ST_OK) {
            printf("OK ROLLED_BACK %" PRId64 "\n", amount);
        }
        return status;
    }
    if (strcmp(tokens[0], "INSPECT") == 0) {
        char id[ID_CAP];
        Task *task = NULL;
        if (arguments != 1) {
            return ST_SYNTAX;
        }
        status = lex_id(tokens[1], id);
        if (status != ST_OK) {
            return status;
        }
        task = reg_find(registry, id);
        if (task == NULL) {
            return ST_NOT_FOUND;
        }
        dom_render(task, out);
        return ST_OK;
    }
    if (strcmp(tokens[0], "FILTER") == 0) {
        FilterSpec spec;
        status = lex_filter(&tokens[1], arguments, &spec);
        if (status != ST_OK) {
            return status;
        }
        return srch_filter(registry, &spec, out);
    }
    if (strcmp(tokens[0], "LEADERBOARD") == 0) {
        int64_t amount = 0;
        if (arguments != 1) {
            return ST_SYNTAX;
        }
        status = lex_integer(tokens[1], 1, 50, &amount);
        if (status != ST_OK) {
            return status;
        }
        return srch_leaderboard(registry, amount, out);
    }
    if (strcmp(tokens[0], "REPORT") == 0) {
        if (arguments != 0) {
            return ST_SYNTAX;
        }
        return met_report(registry, out);
    }
    return ST_UNKNOWN_CMD;
}

int main(void) {
    Registry registry;
    Journal journal;
    Buf out;
    char line[4096];
    bool running = true;
    StatusCode status = reg_init(&registry);
    if (status != ST_OK) {
        printf("ERR INTERNAL\n");
        return 0;
    }
    jrn_init(&journal);
    buf_init(&out);
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        for (char *cursor = tokens[0]; *cursor != '\0'; cursor++) {
            *cursor = (char)toupper((unsigned char)*cursor);
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            running = false;
            continue;
        }
        buf_clear(&out);
        status = execute_command(tokens, count, &registry, &journal, &out);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
        } else if (out.length > 0) {
            fputs(out.data, stdout);
        }
    }
    buf_free(&out);
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
