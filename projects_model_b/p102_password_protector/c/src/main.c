#include "common.h"

static bool is_blank(const char *line) {
    size_t index = 0;
    for (; line[index] != '\0'; ++index) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static void first_verb(const char *line, char *verb, size_t cap) {
    size_t index = 0;
    size_t used = 0;
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
        ++index;
    }
    while (line[index] != '\0' && !isspace((unsigned char)line[index]) &&
           used + 1 < cap) {
        verb[used] = (char)toupper((unsigned char)line[index]);
        used += 1;
        ++index;
    }
    verb[used] = '\0';
}

static bool dispatch(const LexParsed *parsed, OperationEngine *engine,
                     Registry *registry) {
    if (strcmp(parsed->command, "REGISTER") == 0) {
        return ops_register(engine, parsed);
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        return ops_update(engine, parsed);
    }
    if (strcmp(parsed->command, "REMOVE") == 0) {
        return ops_remove(engine, parsed);
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, parsed);
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        return srch_filter(registry, parsed);
    }
    if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, parsed);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        if (parsed->count != 0) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
        met_render_report(registry);
        return err_ok();
    }
    err_set(ST_UNKNOWN, "UNKNOWN");
    return false;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    char line[2048];
    char verb[32];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexParsed parsed;
        if (is_blank(line)) {
            continue;
        }
        first_verb(line, verb, sizeof(verb));
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            break;
        }
        err_clear();
        if (!lex_parse_line(line, &parsed)) {
            printf("ERR %s\n", g_error_code);
            continue;
        }
        if (!dispatch(&parsed, &engine, &registry)) {
            printf("ERR %s\n", g_error_code);
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
