#include "common.h"

static void uppercase_command(char *text) {
    for (char *cursor = text; *cursor != '\0'; cursor++) {
        *cursor = (char)toupper((unsigned char)*cursor);
    }
}

int main(void) {
    OpsEngine engine;
    ops_init(&engine);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }
        char *tokens[LEX_MAX_TOKENS];
        int total = lex_split(line, tokens, LEX_MAX_TOKENS);
        if (total < 0) {
            printf("%s\n", lex_status_text(ST_BAD_ARG));
            continue;
        }
        if (total == 0) {
            continue;
        }
        uppercase_command(tokens[0]);
        char out[768];
        out[0] = '\0';
        StatusCode status = ST_UNKNOWN;
        bool stop = false;
        if (strcmp(tokens[0], "INIT") == 0) {
            status = ops_initialize(&engine, tokens, total, out, sizeof(out));
        } else if (strcmp(tokens[0], "SWAP") == 0) {
            status = ops_swap(&engine, tokens, total, out, sizeof(out));
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            status = ops_undo(&engine, tokens, total, out, sizeof(out));
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            status = ops_filter_color(&engine, tokens, total, out, sizeof(out));
        } else if (strcmp(tokens[0], "HISTORY") == 0) {
            status = ops_history(&engine, tokens, total, out, sizeof(out));
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            status = lex_no_extra(total, 1);
            if (status == ST_OK && !engine.registry.has_game) {
                status = ST_NO_GAME;
            }
            if (status == ST_OK) {
                status = met_report(&engine.registry, out, sizeof(out));
            }
        } else if (strcmp(tokens[0], "EXIT") == 0 ||
                   strcmp(tokens[0], "QUIT") == 0) {
            status = lex_no_extra(total, 1);
            if (status == ST_OK) {
                snprintf(out, sizeof(out), "OK BYE");
                stop = true;
            }
        }

        if (status == ST_OK) {
            printf("%s\n", out);
        } else {
            printf("%s\n", lex_status_text(status));
        }
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
