#include "common.h"

static void emit(const char *line)
{
    if (line != NULL) {
        printf("%s\n", line);
    }
}

int main(void)
{
    Registry registry;
    Journal journal;
    OperationEngine engine;
    StrokeSearch search;
    MetricsCalculator metrics;
    char line[4096];

    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    search.registry = &registry;
    metrics.registry = &registry;
    metrics.engine = &engine;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[PP_MAX_TOKENS];
        char out[PP_LINE_CAP];
        int token_count = lex_tokenize(line, tokens, PP_MAX_TOKENS);
        int nargs;
        const char *error = NULL;

        if (token_count == 0) {
            continue;
        }
        nargs = token_count - 1;
        if (lex_equals_ci(tokens[0], "EXIT") || lex_equals_ci(tokens[0], "QUIT")) {
            if (nargs > 0) {
                emit(PP_ERR_SYNTAX);
            }
            break;
        }
        if (lex_equals_ci(tokens[0], "ADD")) {
            error = ops_add(&engine, &tokens[1], nargs, out, sizeof(out));
            emit(error != NULL ? error : out);
        } else if (lex_equals_ci(tokens[0], "UPDATE")) {
            error = ops_update(&engine, &tokens[1], nargs, out, sizeof(out));
            emit(error != NULL ? error : out);
        } else if (lex_equals_ci(tokens[0], "REMOVE")) {
            error = ops_remove(&engine, &tokens[1], nargs, out, sizeof(out));
            emit(error != NULL ? error : out);
        } else if (lex_equals_ci(tokens[0], "ROLLBACK")) {
            error = ops_rollback(&engine, &tokens[1], nargs, out, sizeof(out));
            emit(error != NULL ? error : out);
        } else if (lex_equals_ci(tokens[0], "FILTER")) {
            char lines[PP_FILTER_LINES][PP_LINE_CAP];
            int count = srch_execute(&search, &tokens[1], nargs, lines,
                                     PP_FILTER_LINES);
            int index;
            if (count < 0) {
                emit(lines[0]);
            } else {
                for (index = 0; index < count; index++) {
                    emit(lines[index]);
                }
            }
        } else if (lex_equals_ci(tokens[0], "REPORT")) {
            char lines[PP_REPORT_LINES][PP_LINE_CAP];
            int count;
            int index;
            if (nargs > 0) {
                emit(PP_ERR_SYNTAX);
                continue;
            }
            count = met_report(&metrics, lines, PP_REPORT_LINES);
            for (index = 0; index < count; index++) {
                emit(lines[index]);
            }
        } else {
            emit(PP_ERR_UNKNOWN);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
