#include "common.h"

static void upper(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; i++) text[i] = (char)toupper((unsigned char)text[i]);
}

static void print_error(StatusCode status) {
    printf("ERR %s\n", status_code(status));
}

static int handle(char **tokens, int n, Registry *registry, Journal *journal) {
    char *command = tokens[0];
    char **args = tokens + 1;
    int argc = n - 1;
    char id[17];
    char text[256];
    StatusCode status;
    upper(command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return 1;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(registry, journal, args, argc, id, sizeof(id));
        if (status != ST_OK) { print_error(status); return 0; }
        printf("OK REGISTERED %s\n", id);
    } else if (strcmp(command, "UPDATE") == 0) {
        status = ops_update(registry, journal, args, argc, id, sizeof(id));
        if (status != ST_OK) { print_error(status); return 0; }
        printf("OK UPDATED %s\n", id);
    } else if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(registry, journal, args, argc, id, sizeof(id));
        if (status != ST_OK) { print_error(status); return 0; }
        printf("OK REMOVED %s\n", id);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps;
        if (argc != 1) { print_error(ST_SYNTAX); return 0; }
        if (!lex_int(args[0], 0, MAX_OBJECTS, &steps)) { print_error(ST_BAD_ARG); return 0; }
        status = ops_rollback(registry, journal, (int)steps);
        if (status != ST_OK) { print_error(status); return 0; }
        printf("OK ROLLBACK %" PRId64 "\n", steps);
    } else if (strcmp(command, "FILTER") == 0) {
        SearchSpec spec;
        const Celestial *rows[MAX_OBJECTS];
        int count;
        status = srch_parse(&spec, args, argc);
        if (status != ST_OK) { print_error(status); return 0; }
        count = srch_filter(registry, &spec, rows, MAX_OBJECTS);
        printf("FILTER %d\n", count);
        for (int i = 0; i < count; i++) {
            met_format(rows[i], text, sizeof(text));
            printf("%s\n", text);
        }
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        const Celestial *rows[MAX_OBJECTS];
        int64_t limit;
        int count;
        if (argc != 1) { print_error(ST_SYNTAX); return 0; }
        if (!lex_int(args[0], 1, MAX_OBJECTS, &limit)) { print_error(ST_BAD_ARG); return 0; }
        count = srch_topk(registry, (int)limit, rows, MAX_OBJECTS);
        printf("LEADERBOARD %d\n", count);
        for (int i = 0; i < count; i++) {
            met_format(rows[i], text, sizeof(text));
            printf("%s\n", text);
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (argc != 0) { print_error(ST_SYNTAX); return 0; }
        met_report(registry, text, sizeof(text));
        printf("%s\n", text);
    } else {
        print_error(ST_UNKNOWN);
    }
    return 0;
}

int main(void) {
    Registry registry;
    Journal *journal = calloc(1, sizeof(Journal));
    char line[LINE_CAP];
    char *tokens[MAX_TOKENS];
    if (journal == NULL) return 1;
    reg_init(&registry);
    jrn_init(journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count < 0) {
            print_error(ST_SYNTAX);
            continue;
        }
        if (count == 0) continue;
        if (handle(tokens, count, &registry, journal)) break;
    }
    free(journal);
    return 0;
}
