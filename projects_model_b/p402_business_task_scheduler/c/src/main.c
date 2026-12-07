#include "common.h"

static const char *TOP_KEYS[] = {"top"};
static const char *STEPS_KEYS[] = {"steps"};

static void print_error(StatusCode status)
{
    printf("ERR %s\n", err_code(status));
}

int main(void)
{
    Registry registry;
    Journal journal;
    char raw[512];
    char top_buffer[16];
    char steps_buffer[16];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Lexed lexed = lex_decode(raw);
        OpResult result;
        Lines lines;
        StatusCode status;
        if (lexed.error != NULL) {
            if (strcmp(lexed.error, "EMPTY_LINE") != 0) {
                printf("ERR %s\n", lexed.error);
            }
            continue;
        }
        if (strcmp(lexed.command, "EXIT") == 0 || strcmp(lexed.command, "QUIT") == 0) {
            break;
        }
        memset(&result, 0, sizeof(result));
        if (strcmp(lexed.command, "REGISTER") == 0) {
            status = ops_register(&registry, &journal, &lexed, &result);
        } else if (strcmp(lexed.command, "UPDATE") == 0) {
            status = ops_update(&registry, &journal, &lexed, &result);
        } else if (strcmp(lexed.command, "ASSIGN") == 0) {
            status = ops_assign(&registry, &journal, &lexed, &result);
        } else if (strcmp(lexed.command, "PROGRESS") == 0) {
            status = ops_progress(&registry, &journal, &lexed, &result);
        } else {
            status = ST_SYNTAX;
        }
        if (strcmp(lexed.command, "REGISTER") == 0 || strcmp(lexed.command, "UPDATE") == 0 ||
            strcmp(lexed.command, "ASSIGN") == 0 || strcmp(lexed.command, "PROGRESS") == 0) {
            if (status == ST_OK) {
                printf("%s\n", result.line);
            } else {
                print_error(status);
            }
            continue;
        }
        if (strcmp(lexed.command, "FILTER") == 0) {
            lines_init(&lines);
            status = srch_filter(&registry, &lexed, &lines);
            if (status != ST_OK) {
                print_error(status);
            } else {
                int index;
                for (index = 0; index < lines.len; ++index) printf("%s\n", lines.items[index]);
            }
            lines_free(&lines);
        } else if (strcmp(lexed.command, "LEADERBOARD") == 0) {
            int64_t top;
            if (lex_require(&lexed, TOP_KEYS, 1, TOP_KEYS, 1) != ST_OK) {
                print_error(ST_BAD_ARG);
                continue;
            }
            (void)top_buffer;
            if (!lex_parse_int(lex_find(&lexed, "top"), 1, 20, &top)) {
                print_error(ST_RANGE);
                continue;
            }
            lines_init(&lines);
            met_leaderboard(&registry, (int)top, &lines);
            {
                int index;
                for (index = 0; index < lines.len; ++index) printf("%s\n", lines.items[index]);
            }
            lines_free(&lines);
        } else if (strcmp(lexed.command, "ROLLBACK") == 0) {
            int64_t steps;
            int revision = 0;
            if (lex_require(&lexed, STEPS_KEYS, 1, STEPS_KEYS, 1) != ST_OK) {
                print_error(ST_BAD_ARG);
                continue;
            }
            (void)steps_buffer;
            if (!lex_parse_int(lex_find(&lexed, "steps"), 1, 1000, &steps)) {
                print_error(ST_RANGE);
                continue;
            }
            status = jrn_undo(&journal, (int)steps, &registry, &revision);
            if (status == ST_EMPTY) {
                print_error(ST_EMPTY);
            } else {
                printf("ROLLBACK undone=%" PRId64 " revision=%d\n", steps, revision);
            }
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
