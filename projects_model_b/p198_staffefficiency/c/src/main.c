#include "common.h"

#define LINE_CAP 4096

static void drain_line(void) {
    int character;
    while ((character = fgetc(stdin)) != '\n' && character != EOF) {
        ;
    }
}

static void dispatch(OperationEngine *engine, const char *command,
                     const TokenList *args, FILE *out) {
    if (strcmp(command, "FILTER") == 0) {
        srch_filter(engine->registry, args, out);
    } else if (strcmp(command, "REPORT") == 0) {
        met_report(engine->registry, args, out);
    } else {
        ops_apply(engine, command, args, out);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[LINE_CAP];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        TokenList args;
        char command[32];
        size_t length = strlen(line);
        if (strchr(line, '\n') == NULL && length == sizeof(line) - 1) {
            drain_line();
            fprintf(stdout, "ERR SYNTAX\n");
            continue;
        }
        lex_init(&tokens);
        if (!lex_split(line, &tokens)) {
            lex_free(&tokens);
            fprintf(stdout, "ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            lex_free(&tokens);
            continue;
        }
        lex_command(&tokens, command);
        if (lex_is_exit(command)) {
            lex_free(&tokens);
            break;
        }
        if (!lex_known_command(command)) {
            fprintf(stdout, "ERR COMMAND\n");
            lex_free(&tokens);
            continue;
        }
        if (tokens.overflow) {
            fprintf(stdout, "ERR SYNTAX\n");
            lex_free(&tokens);
            continue;
        }
        args.items = tokens.items + 1;
        args.count = tokens.count - 1;
        args.capacity = args.count;
        args.overflow = false;
        dispatch(&engine, command, &args, stdout);
        lex_free(&tokens);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
