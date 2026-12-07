#include "common.h"

static const char *KNOWN[] = {"REGISTER", "UPDATE", "PLAN", "LOG", "REMOVE",
                              "FILTER", "ROLLBACK", "REPORT"};

static void upper_command(char *command) {
    for (int index = 0; command[index] != '\0'; index++) {
        if (command[index] >= 'a' && command[index] <= 'z') {
            command[index] = (char)(command[index] - 32);
        }
    }
}

static int known_command(const char *command) {
    for (int index = 0; index < 8; index++) {
        if (strcmp(command, KNOWN[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

static StatusCode dispatch(Registry *reg, Journal *journal, const char *command,
                           char tokens[][MAX_TOKEN + 1], int count) {
    Fields fields;
    if (!lex_parse_fields(tokens + 1, count - 1, &fields)) {
        return ST_SYNTAX;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, journal, &fields);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(reg, journal, &fields);
    }
    if (strcmp(command, "PLAN") == 0) {
        return ops_plan(reg, journal, &fields);
    }
    if (strcmp(command, "LOG") == 0) {
        return ops_log(reg, journal, &fields);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(reg, journal, &fields);
    }
    if (strcmp(command, "FILTER") == 0) {
        return ops_filter(reg, &fields);
    }
    return ops_rollback(reg, journal, &fields);
}

int main(void) {
    static Registry registry;
    static Journal journal;
    char line[1024];
    char tokens[MAX_TOKENS][MAX_TOKEN + 1];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        upper_command(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            return 0;
        }
        if (!known_command(tokens[0])) {
            printf("ERR CMD\n");
            continue;
        }
        if (strcmp(tokens[0], "REPORT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
            } else {
                met_report(&registry);
            }
            continue;
        }
        StatusCode code = dispatch(&registry, &journal, tokens[0], tokens, count);
        if (code != ST_OK) {
            printf("%s\n", met_error_text(code));
        }
    }
    return 0;
}
