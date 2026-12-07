#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "name", "target", "priority", "days"};
static const char *const LOG_KEYS[] = {"id", "slot", "minutes"};
static const char *const UPDATE_KEYS[] = {"id", "target", "priority", "days"};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const BOARD_KEYS[] = {"metric", "limit", "priority", "min"};
static const char *const REPORT_KEYS[] = {"id"};
static const char *const NO_KEYS[] = {""};

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void emit_result(const OpResult *result, const char *command) {
    if (!result->ok) {
        emit_error(result->code);
        return;
    }
    if (result->id[0] != '\0') {
        printf("OK %s id=%s version=%" PRId64 "\n", command, result->id,
               result->version);
    } else {
        printf("OK ROLLBACK version=%" PRId64 "\n", result->version);
    }
}

static bool metric_known(const char *metric) {
    return strcmp(metric, "score") == 0 || strcmp(metric, "minutes") == 0 ||
           strcmp(metric, "adherence") == 0 || strcmp(metric, "streak") == 0;
}

static void handle_register(const ParsedCommand *cmd, OperationEngine *engine) {
    char err[ERR_CODE_LEN];
    char id[17];
    char name[17];
    int64_t target = 0;
    int64_t priority = 0;
    int64_t days_mask = 0;
    if (!lex_reject_unknown(cmd, REGISTER_KEYS, 5, err) ||
        !lex_require(cmd, REGISTER_KEYS, 5, err) ||
        !lex_parse_id(lex_arg(cmd, "id"), id, err) ||
        !lex_parse_name(lex_arg(cmd, "name"), name, err) ||
        !lex_parse_int(lex_arg(cmd, "target"), 1, 1440, &target, err) ||
        !lex_parse_int(lex_arg(cmd, "priority"), 1, 5, &priority, err) ||
        !lex_parse_days(lex_arg(cmd, "days"), &days_mask, err)) {
        emit_error(err);
        return;
    }
    OpResult result = ops_register(engine, id, name, target, priority, days_mask);
    emit_result(&result, "REGISTER");
}

static void handle_log(const ParsedCommand *cmd, OperationEngine *engine) {
    char err[ERR_CODE_LEN];
    char id[17];
    int64_t slot = 0;
    int64_t minutes = 0;
    if (!lex_reject_unknown(cmd, LOG_KEYS, 3, err) ||
        !lex_require(cmd, LOG_KEYS, 3, err) ||
        !lex_parse_id(lex_arg(cmd, "id"), id, err) ||
        !lex_parse_int(lex_arg(cmd, "slot"), 0, 27, &slot, err) ||
        !lex_parse_int(lex_arg(cmd, "minutes"), 0, 1440, &minutes, err)) {
        emit_error(err);
        return;
    }
    OpResult result = ops_log(engine, id, slot, minutes);
    emit_result(&result, "LOG");
}

static void handle_update(const ParsedCommand *cmd, OperationEngine *engine) {
    char err[ERR_CODE_LEN];
    char id[17];
    bool has_target = lex_arg(cmd, "target") != NULL;
    bool has_priority = lex_arg(cmd, "priority") != NULL;
    bool has_days = lex_arg(cmd, "days") != NULL;
    int64_t target = 0;
    int64_t priority = 0;
    int64_t days_mask = 0;
    if (!lex_reject_unknown(cmd, UPDATE_KEYS, 4, err) ||
        !lex_require(cmd, UPDATE_KEYS, 1, err) ||
        (has_target && !lex_parse_int(lex_arg(cmd, "target"), 1, 1440, &target, err)) ||
        (has_priority && !lex_parse_int(lex_arg(cmd, "priority"), 1, 5, &priority, err)) ||
        (has_days && !lex_parse_days(lex_arg(cmd, "days"), &days_mask, err)) ||
        !lex_parse_id(lex_arg(cmd, "id"), id, err)) {
        emit_error(err);
        return;
    }
    OpResult result = ops_update(engine, id, has_target, target, has_priority,
                                 priority, has_days, days_mask);
    emit_result(&result, "UPDATE");
}

static void handle_remove(const ParsedCommand *cmd, OperationEngine *engine) {
    char err[ERR_CODE_LEN];
    char id[17];
    if (!lex_reject_unknown(cmd, REMOVE_KEYS, 1, err) ||
        !lex_require(cmd, REMOVE_KEYS, 1, err) ||
        !lex_parse_id(lex_arg(cmd, "id"), id, err)) {
        emit_error(err);
        return;
    }
    OpResult result = ops_remove(engine, id);
    emit_result(&result, "REMOVE");
}

static void handle_leaderboard(const ParsedCommand *cmd, const Registry *registry) {
    char err[ERR_CODE_LEN];
    int64_t limit = 0;
    int64_t priority = 0;
    int64_t minimum = 0;
    bool has_priority = lex_arg(cmd, "priority") != NULL;
    bool has_minimum = lex_arg(cmd, "min") != NULL;
    if (!lex_reject_unknown(cmd, BOARD_KEYS, 4, err) ||
        !lex_require(cmd, BOARD_KEYS, 2, err)) {
        emit_error(err);
        return;
    }
    const char *metric = lex_arg(cmd, "metric");
    if (!metric_known(metric)) {
        emit_error("BAD_VALUE");
        return;
    }
    if (!lex_parse_int(lex_arg(cmd, "limit"), 1, 10, &limit, err) ||
        (has_priority && !lex_parse_int(lex_arg(cmd, "priority"), 1, 5, &priority, err)) ||
        (has_minimum && !lex_parse_int(lex_arg(cmd, "min"), 0, 100000, &minimum, err))) {
        emit_error(err);
        return;
    }
    MetricsList rows;
    char line[256];
    srch_leaderboard(registry, metric, limit, has_priority, priority, minimum, &rows);
    met_format_header(metric, rows.count, line, sizeof(line));
    printf("%s\n", line);
    for (int index = 0; index < rows.count; ++index) {
        met_format_rank(index + 1, &rows.rows[index], metric, line, sizeof(line));
        printf("%s\n", line);
    }
}

static void handle_report(const ParsedCommand *cmd, Registry *registry) {
    char err[ERR_CODE_LEN];
    char id[17];
    if (!lex_reject_unknown(cmd, REPORT_KEYS, 1, err) ||
        !lex_require(cmd, REPORT_KEYS, 1, err) ||
        !lex_parse_id(lex_arg(cmd, "id"), id, err)) {
        emit_error(err);
        return;
    }
    Routine *routine = reg_find(registry, id);
    if (routine == NULL) {
        emit_error("NOT_FOUND");
        return;
    }
    Metrics stats = met_evaluate(routine);
    char line[512];
    met_format_report(&stats, line, sizeof(line));
    printf("%s\n", line);
}

static bool handle_line(const char *line, Registry *registry,
                        OperationEngine *engine) {
    ParsedCommand cmd;
    char err[ERR_CODE_LEN];
    if (!lex_parse_line(line, &cmd, err)) {
        emit_error(err);
        return false;
    }
    if (cmd.command[0] == '\0') {
        return false;
    }
    if (strcmp(cmd.command, "EXIT") == 0 || strcmp(cmd.command, "QUIT") == 0) {
        if (cmd.count > 0) {
            emit_error("SYNTAX");
            return false;
        }
        return true;
    }
    if (strcmp(cmd.command, "REGISTER") == 0) {
        handle_register(&cmd, engine);
    } else if (strcmp(cmd.command, "LOG") == 0) {
        handle_log(&cmd, engine);
    } else if (strcmp(cmd.command, "UPDATE") == 0) {
        handle_update(&cmd, engine);
    } else if (strcmp(cmd.command, "REMOVE") == 0) {
        handle_remove(&cmd, engine);
    } else if (strcmp(cmd.command, "ROLLBACK") == 0) {
        if (!lex_reject_unknown(&cmd, NO_KEYS, 0, err)) {
            emit_error(err);
            return false;
        }
        OpResult result = ops_rollback(engine);
        emit_result(&result, "ROLLBACK");
    } else if (strcmp(cmd.command, "LEADERBOARD") == 0) {
        handle_leaderboard(&cmd, registry);
    } else if (strcmp(cmd.command, "REPORT") == 0) {
        handle_report(&cmd, registry);
    } else {
        emit_error("UNKNOWN_COMMAND");
    }
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[LINE_LIMIT + 2];
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length > LINE_LIMIT) {
            emit_error("LINE_TOO_LONG");
            while (length > 0 && line[length - 1] != '\n' && !feof(stdin)) {
                if (fgets(line, sizeof(line), stdin) == NULL) {
                    break;
                }
                length = strlen(line);
            }
            continue;
        }
        if (handle_line(line, &registry, &engine)) {
            break;
        }
    }
    return 0;
}
