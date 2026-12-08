#include "common.h"

static bool is_blank(const char *line) {
    for (size_t index = 0; line[index] != '\0'; ++index) {
        if (!isspace((unsigned char)line[index])) return false;
    }
    return true;
}

static int dispatch(Registry *reg, const ParsedLine *line) {
    const char *command = line->command;
    if (strcmp(command, "EXIT") == 0) return 1;
    StatusCode status;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(reg, line);
    } else if (strcmp(command, "APPEND") == 0) {
        status = ops_append(reg, line);
    } else if (strcmp(command, "UPDATE") == 0) {
        status = ops_update(reg, line);
    } else if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(reg, line);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        status = ops_rollback(reg, line);
    } else if (strcmp(command, "QUERY") == 0) {
        status = srch_query(reg, line);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        status = srch_leaderboard(reg, line);
    } else if (strcmp(command, "REPORT") == 0) {
        const char *id = lex_value(line, "id");
        if (id == NULL) {
            status = ST_SYNTAX;
        } else {
            Track *track = reg_get(reg, id);
            if (track == NULL) {
                status = ST_NOT_FOUND;
            } else {
                char report[512];
                status = met_report(track, report, sizeof(report)) ? ST_OK : ST_BAD_ARG;
                if (status == ST_OK) printf("%s\n", report);
            }
        }
    } else {
        status = ST_CMD;
    }
    if (status != ST_OK) printf("ERR %s\n", st_code(status));
    return 0;
}

int main(void) {
    Registry registry;
    reg_init(&registry);
    jrn_reset();
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t cut = strcspn(line, "\r\n");
        line[cut] = '\0';
        if (is_blank(line)) continue;
        ParsedLine parsed;
        StatusCode status = lex_split(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (dispatch(&registry, &parsed)) break;
    }
    return 0;
}
