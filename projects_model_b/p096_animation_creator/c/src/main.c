#include "common.h"

static bool is_blank(const char *line)
{
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

static bool is_mutation(const char *command)
{
    return strcmp(command, "REGISTER") == 0 ||
           strcmp(command, "KEYFRAME") == 0 ||
           strcmp(command, "REMOVE") == 0 ||
           strcmp(command, "ROLLBACK") == 0;
}

int main(void)
{
    Registry registry;
    Journal journal;
    Ops ops;
    reg_init(&registry);
    jrn_init(&journal);
    ops.registry = &registry;
    ops.journal = &journal;
    char input[INPUT_CAPACITY];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        if (is_blank(input)) {
            continue;
        }
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int token_count = 0;
        StatusCode status = lex_tokenize(input, tokens, &token_count);
        if (status != ST_OK || token_count == 0) {
            printf("ERR %s\n", lex_status_code(status == ST_OK ? ST_SYNTAX : status));
            continue;
        }
        lex_to_upper(tokens[0]);
        Args args;
        status = lex_decode_args(tokens, token_count, 1, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (args.count != 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        Lines output;
        lines_init(&output);
        if (is_mutation(tokens[0])) {
            status = ops_execute(&ops, tokens[0], &args, &output);
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            status = srch_filter(&registry, &args, &output);
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            status = met_report(&registry, &args, &output);
        } else if (strcmp(tokens[0], "LEADERBOARD") == 0) {
            status = met_leaderboard(&registry, &args, &output);
        } else {
            status = ST_UNKNOWN;
        }
        if (status == ST_OK) {
            for (int i = 0; i < output.count; ++i) {
                printf("%s\n", output.items[i]);
            }
        } else {
            printf("ERR %s\n", lex_status_code(status));
        }
        lines_free(&output);
    }
    jrn_free(&journal);
    return 0;
}
