#include "common.h"

static void run_inspect(Registry *reg, char **args, int argc) {
    if (argc != 1) {
        puts("ERR SYNTAX");
    } else if (!lex_id(args[0])) {
        puts("ERR ARG");
    } else {
        const Document *doc = reg_find(reg, args[0]);
        if (doc == NULL) {
            puts("ERR NOT_FOUND");
        } else {
            char line[256];
            met_document(doc, line, sizeof(line));
            puts(line);
        }
    }
}

static void run_filter(Registry *reg, char **args, int argc) {
    if (argc != 6) {
        puts("ERR SYNTAX");
        return;
    }
    if (strcmp(args[0], "*") != 0 && !lex_category(args[0])) {
        puts("ERR ARG");
        return;
    }
    SortMode mode;
    if (!srch_mode(args[4], &mode)) {
        puts("ERR ARG");
        return;
    }
    int64_t minimum = 0, maximum = 0, security = 0, limit = 0;
    bool numbers = lex_amount(args[1], &minimum) &&
                   lex_amount(args[2], &maximum) &&
                   lex_security(args[3], &security) &&
                   lex_limit(args[5], &limit);
    if (!numbers) {
        puts("ERR RANGE");
        return;
    }
    if (minimum > maximum) {
        puts("ERR RANGE");
        return;
    }
    Document rows[MAX_DOCS];
    int count = 0;
    srch_filter(reg, args[0], minimum, maximum, security, mode, limit, rows, &count);
    printf("FILTER count=%d\n", count);
    for (int index = 0; index < count; index++) {
        char line[256];
        met_row(&rows[index], line, sizeof(line));
        puts(line);
    }
}

static void run_report(Registry *reg, char **args, int argc) {
    if (argc != 2) {
        puts("ERR SYNTAX");
        return;
    }
    int64_t day = 0, top_k = 0;
    if (!lex_day(args[0], &day) || !lex_topk(args[1], &top_k)) {
        puts("ERR RANGE");
        return;
    }
    Document docs[MAX_DOCS];
    int count = 0;
    reg_records(reg, docs, &count);
    char output[MAX_REPORT];
    met_report(day, docs, count, (int)top_k, output, sizeof(output));
    fputs(output, stdout);
}

int main(void) {
    Registry registry;
    JournalLog journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int argc = lex_split(line, tokens, MAX_TOKENS);
        if (argc <= 0) {
            if (argc < 0) {
                puts("ERR SYNTAX");
            }
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char *command = tokens[0];
        char **args = &tokens[1];
        int arg_count = argc - 1;
        char message[256];
        if (strcmp(command, "REGISTER") == 0) {
            ops_register(&registry, &journal, args, arg_count, message, sizeof(message));
            puts(message);
        } else if (strcmp(command, "UPDATE") == 0) {
            ops_update(&registry, &journal, args, arg_count, message, sizeof(message));
            puts(message);
        } else if (strcmp(command, "REMOVE") == 0) {
            ops_remove(&registry, &journal, args, arg_count, message, sizeof(message));
            puts(message);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&registry, &journal, args, arg_count, message, sizeof(message));
            puts(message);
        } else if (strcmp(command, "INSPECT") == 0) {
            run_inspect(&registry, args, arg_count);
        } else if (strcmp(command, "FILTER") == 0) {
            run_filter(&registry, args, arg_count);
        } else if (strcmp(command, "REPORT") == 0) {
            run_report(&registry, args, arg_count);
        } else {
            puts("ERR SYNTAX");
        }
    }
    jrn_free(&journal);
    return 0;
}
