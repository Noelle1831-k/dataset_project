#include "common.h"

static bool blank_line(const char *line) {
    for (size_t index = 0; line[index] != '\0'; index += 1) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static Result dispatch(const ParseResult *parsed, OpsEngine *engine,
                       Registry *registry, Journal *journal, FILE *out) {
    if (strcmp(parsed->command, "REGISTER") == 0
        || strcmp(parsed->command, "UPDATE") == 0
        || strcmp(parsed->command, "REMOVE") == 0
        || strcmp(parsed->command, "ROLLBACK") == 0) {
        return ops_execute(engine, parsed->command, parsed->pairs, parsed->pair_count, out);
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        return srch_filter(registry, parsed->pairs, parsed->pair_count, out);
    }
    if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, parsed->pairs, parsed->pair_count, out);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        if (parsed->pair_count > 0) {
            return res_error(ST_BAD_ARG, "EXTRA_ARG");
        }
        return met_report(registry, journal, out);
    }
    return res_error(ST_BAD_ARG, "UNKNOWN_CMD");
}

int main(void) {
    Registry registry;
    Journal journal;
    OpsEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length == sizeof(line) - 1 && line[length - 1] != '\n' && !feof(stdin)) {
            int ch = 0;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
                continue;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (length > 0 && line[length - 1] == '\r') {
            line[length - 1] = '\0';
        }
        if (blank_line(line)) {
            continue;
        }
        ParseResult parsed;
        lex_parse(line, &parsed);
        if (!parsed.ok) {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0
            || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.pair_count > 0) {
                printf("ERR EXTRA_ARG\n");
                continue;
            }
            break;
        }
        Result result = dispatch(&parsed, &engine, &registry, &journal, stdout);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
