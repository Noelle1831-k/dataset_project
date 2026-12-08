#include "common.h"

static OperationEngine ENGINE;

static void dispatch_command(const ParsedLine *parsed) {
    if (strcmp(parsed->command, "LOAD") == 0) {
        ops_load(&ENGINE, parsed);
    } else if (strcmp(parsed->command, "UPDATE") == 0) {
        ops_update(&ENGINE, parsed);
    } else if (strcmp(parsed->command, "REMOVE") == 0) {
        ops_remove(&ENGINE, parsed);
    } else if (strcmp(parsed->command, "BLEND") == 0) {
        ops_blend(&ENGINE, parsed);
    } else if (strcmp(parsed->command, "ROLLBACK") == 0) {
        ops_rollback(&ENGINE, parsed);
    } else if (strcmp(parsed->command, "INSPECT") == 0) {
        ops_inspect(&ENGINE, parsed);
    } else if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        ops_leaderboard(&ENGINE, parsed);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    reg_init(&ENGINE.registry);
    jrn_init(&ENGINE.journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        lex_parse_line(line, &parsed);
        if (parsed.status != ST_OK) {
            printf("ERR %s\n", met_status_name(parsed.status));
            continue;
        }
        if (parsed.stop) break;
        if (parsed.command[0] == '\0') continue;
        dispatch_command(&parsed);
    }
    return 0;
}
