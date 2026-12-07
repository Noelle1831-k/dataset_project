#include "app.h"

static const char *cmd_undo(City *city, Recorder *rec, char **tokens, int ntok) {
    (void)tokens;
    if (ntok != 1) {
        return "ARG";
    }
    int kind = undo(city, rec);
    if (kind < 0) {
        return "UNDO";
    }
    const char *names[4] = {"ADD", "DROP", "SIGNAL", "STEP"};
    printf("UNDO %s\n", names[kind]);
    return NULL;
}

const char *dispatch(City *city, Recorder *rec, char **tokens, int ntok) {
    if (ntok == 0) {
        return NULL;
    }
    const char *verb = tokens[0];
    if (strcmp(verb, "QUIT") == 0 || strcmp(verb, "EOF") == 0) {
        return NULL;
    }
    if (strcmp(verb, "INIT") == 0) {
        return cmd_init(city, tokens, ntok);
    }
    if (!city->initialized) {
        return "SYNTAX";
    }
    if (strcmp(verb, "ADD") == 0) {
        return cmd_add(city, tokens, ntok, rec);
    }
    if (strcmp(verb, "DROP") == 0) {
        return cmd_drop(city, tokens, ntok, rec);
    }
    if (strcmp(verb, "SIGNAL") == 0) {
        return cmd_signal(city, tokens, ntok, rec);
    }
    if (strcmp(verb, "STEP") == 0) {
        return cmd_step(city, tokens, ntok, rec);
    }
    if (strcmp(verb, "UNDO") == 0) {
        return cmd_undo(city, rec, tokens, ntok);
    }
    if (strcmp(verb, "QUERY") == 0) {
        return cmd_query(city, tokens, ntok);
    }
    if (strcmp(verb, "RANK") == 0) {
        return cmd_rank(city, tokens, ntok);
    }
    if (strcmp(verb, "STATS") == 0) {
        return cmd_stats(city, tokens, ntok);
    }
    return "SYNTAX";
}

int main(void) {
    static char line[8192];
    char *tokens[MAX_TOKENS];
    City city;
    Recorder rec;
    city_init(&city);
    rec_init(&rec);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        const char *error = dispatch(&city, &rec, tokens, ntok);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
    }
    rec_free(&rec);
    return 0;
}
