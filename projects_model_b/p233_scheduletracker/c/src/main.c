#include "common.h"

static void uppercase(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

static void print_line(const char *text) {
    printf("%s\n", text);
}

static void handle_filter(const TokenList *tokens, Registry *registry) {
    if (tokens->count != 4) {
        print_line("ERR SYNTAX");
        return;
    }
    int64_t from = 0, to = 0, priority = 0;
    if (!lex_parse_i64(tokens->text[1], &from) ||
        !lex_parse_i64(tokens->text[2], &to) ||
        !lex_parse_i64(tokens->text[3], &priority)) {
        print_line("ERR ARG");
        return;
    }
    if (!lex_window_ok(from, to) || !lex_priority_ok(priority)) {
        print_line("ERR RANGE");
        return;
    }
    int64_t count = 0;
    Task *tasks = reg_all_sorted(registry, &count);
    Task *selected = NULL;
    int64_t found = srch_filter(tasks, count, from, to, priority, &selected);
    srch_print_filter(selected, found);
    free(selected);
    free(tasks);
}

static void handle_leaderboard(const TokenList *tokens, Registry *registry) {
    if (tokens->count != 2) {
        print_line("ERR SYNTAX");
        return;
    }
    int64_t limit = 0;
    if (!lex_parse_i64(tokens->text[1], &limit)) {
        print_line("ERR ARG");
        return;
    }
    if (!lex_limit_ok(limit)) {
        print_line("ERR RANGE");
        return;
    }
    int64_t count = 0;
    Task *tasks = reg_all_sorted(registry, &count);
    Task *ranked = NULL;
    int64_t found = srch_leaderboard(tasks, count, limit, &ranked);
    srch_print_leaderboard(ranked, found);
    free(ranked);
    free(tasks);
}

static void handle_command(TokenList *tokens, Registry *registry,
                           Journal *journal, bool *stop) {
    char command[TOKEN_LEN];
    snprintf(command, sizeof(command), "%s", tokens->text[0]);
    uppercase(command);
    char output[512];
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return;
    }
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(tokens, registry, journal, output, sizeof(output));
        print_line(output);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(tokens, registry, journal, output, sizeof(output));
        print_line(output);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(tokens, registry, journal, output, sizeof(output));
        print_line(output);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(tokens, registry, journal, output, sizeof(output));
        print_line(output);
    } else if (strcmp(command, "FILTER") == 0) {
        handle_filter(tokens, registry);
    } else if (strcmp(command, "REPORT") == 0 && tokens->count == 1) {
        met_render_report(registry, output, sizeof(output));
        print_line(output);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        handle_leaderboard(tokens, registry);
    } else {
        print_line("ERR SYNTAX");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[LINE_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (!lex_tokens(line, &tokens)) {
            print_line("ERR SYNTAX");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        bool stop = false;
        handle_command(&tokens, &registry, &journal, &stop);
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
