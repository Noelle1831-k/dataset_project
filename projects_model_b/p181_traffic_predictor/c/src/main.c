#include "common.h"

static void emit_error(const char *code)
{
    printf("ERR %s\n", code);
}

static void route(OperationEngine *engine, const char *command,
                  char *args[], int argc)
{
    if (strcmp(command, "REGISTER") == 0) {
        OpResult result = ops_register(engine, args, argc);
        if (!result.ok) {
            emit_error(result.code);
            return;
        }
        printf("OK REGISTER id=%s corridor=%s\n", result.id, result.corridor);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        OpResult result = ops_update(engine, args, argc);
        if (!result.ok) {
            emit_error(result.code);
            return;
        }
        printf("OK UPDATE id=%s field=%s value=%s\n",
               result.id, result.field, result.value_text);
        return;
    }
    if (strcmp(command, "PREDICT") == 0) {
        if (argc != 2) {
            emit_error("BAD_ARITY");
            return;
        }
        if (!lex_is_token(args[0])) {
            emit_error("BAD_ID");
            return;
        }
        IntResult hour = lex_parse_bounded(args[1], 0, 23);
        if (!hour.ok) {
            emit_error(hour.error);
            return;
        }
        OpResult result = ops_forecast(engine, args[0], hour.value);
        if (!result.ok) {
            emit_error(result.code);
            return;
        }
        printf("PREDICT id=%s hour=%" PRId64 " speed_kph=%" PRId64
               " travel_sec=%" PRId64 " delay_sec=%" PRId64
               " demand_vph=%" PRId64 " level=%s alert=%d\n",
               result.segment.id, hour.value, result.forecast.speed,
               result.forecast.travel, result.forecast.delay,
               result.forecast.demand, result.forecast.level,
               result.forecast.alert);
        return;
    }
    if (strcmp(command, "FILTER") == 0) {
        if (argc != 3) {
            emit_error("BAD_ARITY");
            return;
        }
        if (!lex_is_token(args[0])) {
            emit_error("BAD_ID");
            return;
        }
        IntResult hour = lex_parse_bounded(args[1], 0, 23);
        if (!hour.ok) {
            emit_error(hour.error);
            return;
        }
        IntResult bound = lex_parse_bounded(args[2], 0, 100000);
        if (!bound.ok) {
            emit_error(bound.error);
            return;
        }
        FilterResult result;
        srch_filter(&engine->registry, args[0], hour.value, bound.value, &result);
        char text[16384];
        met_format_filter(text, sizeof(text), args[0], hour.value,
                          bound.value, &result);
        printf("%s\n", text);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (argc != 2) {
            emit_error("BAD_ARITY");
            return;
        }
        IntResult hour = lex_parse_bounded(args[0], 0, 23);
        if (!hour.ok) {
            emit_error(hour.error);
            return;
        }
        IntResult limit = lex_parse_bounded(args[1], 1, 50);
        if (!limit.ok) {
            emit_error(limit.error);
            return;
        }
        Board board;
        srch_leaderboard(&engine->registry, hour.value, limit.value, &board);
        char line[512];
        met_format_board_head(line, sizeof(line), hour.value, limit.value, &board);
        printf("%s\n", line);
        for (int i = 0; i < board.count; i++) {
            met_format_rank(line, sizeof(line), i + 1, &board.rows[i]);
            printf("%s\n", line);
        }
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (argc != 1) {
            emit_error("BAD_ARITY");
            return;
        }
        IntResult hour = lex_parse_bounded(args[0], 0, 23);
        if (!hour.ok) {
            emit_error(hour.error);
            return;
        }
        ReportStats stats;
        met_evaluate(&engine->registry, hour.value, engine->alerts, &stats);
        char line[512];
        met_format_report(line, sizeof(line), hour.value, &stats);
        printf("%s\n", line);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (argc != 1) {
            emit_error("BAD_ARITY");
            return;
        }
        IntResult steps = lex_parse_bounded(args[0], 0, 1000);
        if (!steps.ok) {
            emit_error(steps.error);
            return;
        }
        OpResult result = ops_rollback(engine, steps.value);
        if (!result.ok) {
            emit_error(result.code);
            return;
        }
        printf("ROLLBACK requested=%" PRId64 " restored=%" PRId64 "\n",
               result.requested, result.restored);
        return;
    }
    emit_error("UNKNOWN_COMMAND");
}

int main(void)
{
    OperationEngine engine;
    ops_init(&engine);
    char line[LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexedLine parsed;
        if (!lex_line(line, &parsed)) {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        route(&engine, parsed.command, parsed.args, parsed.argc);
    }
    jrn_clear(&engine.journal);
    return 0;
}
