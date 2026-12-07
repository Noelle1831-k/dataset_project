#include "common.h"

static void show_error(StatusCode code) {
    printf("ERR %s\n", lex_error_name(code));
}

int main(void) {
    static Engine engine;
    char line[LINE_CAP];
    char *tokens[LEX_MAX_TOKENS];
    reg_init(&engine.reg);
    jrn_init(&engine.journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, LEX_MAX_TOKENS);
        if (count < 0) {
            show_error(ST_BAD_ARG);
            continue;
        }
        if (count == 0) continue;
        const char *command = tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        if (!lex_known_command(command)) {
            show_error(ST_CMD);
            continue;
        }
        StatusCode code = ST_OK;
        char output[256];
        if (strcmp(command, "REGISTER") == 0) {
            int64_t tier = 0;
            if (count != 4) code = ST_BAD_ARG;
            else if (!lex_valid_id(tokens[1])) code = ST_SYNTAX;
            else if (!dom_valid_field(tokens[2])) code = ST_BAD_FIELD;
            else if (!lex_parse_int(tokens[3], 1, 5, &tier)) code = ST_BAD_TIER;
            else code = ops_register(&engine.reg, tokens[1], tokens[2], (int)tier, output, sizeof(output));
        } else if (strcmp(command, "RUN") == 0) {
            int64_t samples = 0;
            if (count != 3) code = ST_BAD_ARG;
            else if (!lex_valid_id(tokens[1])) code = ST_SYNTAX;
            else if (!lex_parse_int(tokens[2], 1, 200, &samples)) code = ST_RANGE;
            else code = ops_run(&engine.reg, &engine.journal, tokens[1], samples, output, sizeof(output));
        } else if (strcmp(command, "UPDATE") == 0) {
            int64_t tier = 0;
            if (count != 3) code = ST_BAD_ARG;
            else if (!lex_valid_id(tokens[1])) code = ST_SYNTAX;
            else if (!lex_parse_int(tokens[2], 1, 5, &tier)) code = ST_BAD_TIER;
            else code = ops_update(&engine.reg, &engine.journal, tokens[1], (int)tier, output, sizeof(output));
        } else if (strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0) {
            if (count != 2) code = ST_BAD_ARG;
            else if (!lex_valid_id(tokens[1])) code = ST_SYNTAX;
            else if (strcmp(command, "REMOVE") == 0) {
                code = ops_remove(&engine.reg, &engine.journal, tokens[1], output, sizeof(output));
            } else {
                code = ops_rollback(&engine.reg, &engine.journal, tokens[1], output, sizeof(output));
            }
        } else if (strcmp(command, "FILTER") == 0) {
            Query query;
            FilterResult result;
            code = srch_build_query((const char **)&tokens[1], count - 1, &query);
            if (code == ST_OK) {
                srch_filter(&engine.reg, &query, &result);
                printf("COUNT %d\n", result.total);
                for (int i = 0; i < result.shown; ++i) {
                    char row[256];
                    srch_format_row(&result.rows[i], row, sizeof(row));
                    puts(row);
                }
            }
        } else if (count != 1) {
            code = ST_BAD_ARG;
        } else {
            MetricReport report;
            char text[768];
            met_calculate(&engine.reg, &report);
            met_render(&report, text, sizeof(text));
            fputs(text, stdout);
        }
        if (code != ST_OK && strcmp(command, "FILTER") != 0) show_error(code);
        else if (code != ST_OK) show_error(code);
        else if (strcmp(command, "FILTER") != 0 && strcmp(command, "REPORT") != 0) puts(output);
    }
    return 0;
}
