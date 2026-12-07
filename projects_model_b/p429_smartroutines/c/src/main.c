#include "common.h"

typedef struct {
    const char *verb;
    int arity;
} CommandSpec;

static const CommandSpec COMMANDS[] = {
    {"ADD", 7}, {"UPDATE", 5}, {"PROFILE", 6}, {"GEN", 3}, {"FILTER", 3},
    {"LOG", 5}, {"REPORT", 2}, {"LEADERBOARD", 2}, {"ROLLBACK", 2},
};

static int find_arity(const char *verb) {
    int size = (int)(sizeof(COMMANDS) / sizeof(COMMANDS[0]));
    for (int i = 0; i < size; i++) {
        if (strcmp(COMMANDS[i].verb, verb) == 0) {
            return COMMANDS[i].arity;
        }
    }
    return -1;
}

static void upper_token(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length >= cap) {
        length = cap - 1;
    }
    for (size_t i = 0; i < length; i++) {
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[length] = '\0';
}

static ErrCode dispatch(Registry *registry, Journal *journal, const char *verb,
                        char **args) {
    if (strcmp(verb, "ADD") == 0) {
        return ops_add(registry, journal, args);
    }
    if (strcmp(verb, "UPDATE") == 0) {
        return ops_update(registry, journal, args);
    }
    if (strcmp(verb, "PROFILE") == 0) {
        return ops_profile(registry, journal, args);
    }
    if (strcmp(verb, "GEN") == 0) {
        return ops_gen(registry, journal, args);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return ops_filter(registry, args);
    }
    if (strcmp(verb, "LOG") == 0) {
        return ops_log(registry, journal, args);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return ops_report(registry, args);
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        return ops_leaderboard(registry, args);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, args);
    }
    return ERR_UNKNOWN;
}

int main(void) {
    Registry registry;
    reg_init(&registry);
    Journal journal;
    jrn_init(&journal, &registry);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char verb[32];
        upper_token(tokens[0], verb, sizeof(verb));
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            break;
        }
        int arity = find_arity(verb);
        if (arity < 0) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        if (count != arity) {
            printf("ERR SYNTAX\n");
            continue;
        }
        ErrCode rc = dispatch(&registry, &journal, verb, &tokens[1]);
        if (rc != ERR_NONE) {
            printf("ERR %s\n", err_name(rc));
        }
    }
    jrn_free(&journal);
    return 0;
}
