#include "common.h"

static bool known_command(const char *command) {
    return strcmp(command, "init") == 0 || strcmp(command, "spawn") == 0 ||
           strcmp(command, "fire") == 0 || strcmp(command, "move") == 0 ||
           strcmp(command, "upgrade") == 0 || strcmp(command, "rollback") == 0 ||
           strcmp(command, "report") == 0;
}

static void route_report(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"mode"};
    const char *raw_mode = lex_get(parsed, "mode");
    if (raw_mode == NULL) {
        printf("ERR ARG\n");
        return;
    }
    char mode[MAX_KIND];
    snprintf(mode, sizeof(mode), "%s", raw_mode);
    lex_lower(mode);
    const char *bad = lex_require(parsed, required, 1, NULL, 0);
    if (strcmp(mode, "state") == 0) {
        if (bad != NULL) {
            printf("ERR %s\n", bad);
        } else {
            met_state(eng->reg);
        }
        return;
    }
    if (strcmp(mode, "stats") == 0) {
        if (bad != NULL) {
            printf("ERR %s\n", bad);
        } else {
            met_stats(eng->reg);
        }
        return;
    }
    if (strcmp(mode, "enemies") == 0) {
        srch_enemies(eng->reg, parsed);
        return;
    }
    if (strcmp(mode, "top") == 0) {
        srch_top(eng->reg, parsed);
        return;
    }
    printf("ERR ARG\n");
}

int main(void) {
    static Journal journal;
    Registry registry;
    memset(&registry, 0, sizeof(registry));
    OpsEngine engine = {&registry, &journal};
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        lex_parse(line, &parsed);
        if (parsed.blank) {
            continue;
        }
        if (parsed.syntax) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(parsed.command, "exit") == 0 || strcmp(parsed.command, "quit") == 0) {
            if (parsed.field_count > 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        if (!known_command(parsed.command)) {
            printf("ERR COMMAND\n");
            continue;
        }
        if (!registry.initialized && strcmp(parsed.command, "init") != 0) {
            printf("ERR STATE\n");
            continue;
        }
        if (strcmp(parsed.command, "init") == 0) {
            ops_init(&engine, &parsed);
        } else if (strcmp(parsed.command, "spawn") == 0) {
            ops_spawn(&engine, &parsed);
        } else if (strcmp(parsed.command, "fire") == 0) {
            ops_fire(&engine, &parsed);
        } else if (strcmp(parsed.command, "move") == 0) {
            ops_move(&engine, &parsed);
        } else if (strcmp(parsed.command, "upgrade") == 0) {
            ops_upgrade(&engine, &parsed);
        } else if (strcmp(parsed.command, "rollback") == 0) {
            ops_rollback(&engine, &parsed);
        } else {
            route_report(&engine, &parsed);
        }
    }
    return 0;
}
