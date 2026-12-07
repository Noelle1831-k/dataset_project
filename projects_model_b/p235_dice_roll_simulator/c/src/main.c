#include "common.h"

static const char *REPORT_KEYS[] = {"k", "min"};

static bool line_is_blank(const char *line) {
    for (int i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

static void emit_status(StatusCode status) {
    if (status != ST_OK) {
        printf("%s\n", status_error(status));
    }
}

static void handle_stats(Engine *engine, const Command *cmd) {
    int64_t sums[MAX_ROLLS];
    int count = 0;
    if (!engine->ready) {
        printf("ERR STATE\n");
        return;
    }
    if (cmd->argc > 0) {
        printf("ERR ARG\n");
        return;
    }
    if (reg_size(&engine->registry) == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    count = reg_sums(&engine->registry, sums, MAX_ROLLS);
    met_print_stats(sums, count);
}

static void handle_report(Engine *engine, const Command *cmd) {
    static Roll records[MAX_ROLLS];
    static Roll filtered[MAX_ROLLS];
    bool present = false;
    int64_t value = 0;
    int64_t k = 3;
    int64_t low = 0;
    int count = 0;
    int kept = 0;
    StatusCode status = ST_OK;
    if (!engine->ready) {
        printf("ERR STATE\n");
        return;
    }
    status = lex_check_keys(cmd, REPORT_KEYS, 2);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    status = lex_get_int(cmd, "k", 1, 10, &present, &value);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    if (present) {
        k = value;
    }
    status = lex_get_int(cmd, "min", 0, 10000, &present, &value);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    if (present) {
        low = value;
    }
    count = reg_all(&engine->registry, records, MAX_ROLLS);
    srch_filter_by_sum(records, count, low, 10000, filtered, &kept);
    if (kept == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    srch_print_leaderboard(filtered, kept, k);
}

static bool run_command(Engine *engine, const Command *cmd) {
    StatusCode status = ST_OK;
    if (strcmp(cmd->name, "EXIT") == 0 || strcmp(cmd->name, "QUIT") == 0) {
        if (cmd->argc > 0) {
            printf("ERR ARG\n");
            return false;
        }
        printf("BYE\n");
        return true;
    }
    if (strcmp(cmd->name, "INIT") == 0) {
        status = ops_init(engine, cmd);
    } else if (strcmp(cmd->name, "ROLL") == 0) {
        status = ops_roll(engine, cmd);
    } else if (strcmp(cmd->name, "EVAL") == 0) {
        status = ops_eval(engine, cmd);
    } else if (strcmp(cmd->name, "UNDO") == 0) {
        status = ops_undo(engine, cmd);
    } else if (strcmp(cmd->name, "STATS") == 0) {
        handle_stats(engine, cmd);
        return false;
    } else if (strcmp(cmd->name, "REPORT") == 0) {
        handle_report(engine, cmd);
        return false;
    } else {
        printf("ERR SYNTAX\n");
        return false;
    }
    emit_status(status);
    return false;
}

int main(void) {
    static Engine engine;
    static char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command cmd;
        StatusCode status = ST_OK;
        if (line_is_blank(line)) {
            continue;
        }
        status = lex_tokenize(line, &cmd);
        if (status != ST_OK) {
            printf("%s\n", status_error(status));
            continue;
        }
        if (run_command(&engine, &cmd)) {
            break;
        }
    }
    return 0;
}
