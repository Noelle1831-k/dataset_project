#include "common.h"

static bool blank_line(const char *line) {
    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) return false;
    }
    return true;
}

static StatusCode dispatch(Command *cmd, Registry *reg, Journal *journal) {
    if (strcmp(cmd->verb, "LOAD") == 0) return ops_load(reg, journal, cmd);
    if (strcmp(cmd->verb, "PIXEL") == 0) return ops_pixel(reg, journal, cmd);
    if (strcmp(cmd->verb, "GENERATE") == 0) return ops_generate(reg, cmd);
    if (strcmp(cmd->verb, "FILTER") == 0) return ops_filter(reg, cmd);
    if (strcmp(cmd->verb, "INSPECT") == 0) return ops_inspect(reg, cmd);
    if (strcmp(cmd->verb, "ROLLBACK") == 0) return ops_rollback(reg, journal, cmd);
    if (strcmp(cmd->verb, "LEADERBOARD") == 0) return ops_leaderboard(reg, cmd);
    return ST_SYNTAX;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    char line[LINE_CAP];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command cmd;
        StatusCode status;
        if (blank_line(line)) continue;
        status = lex_parse(&cmd, line);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (strcmp(cmd.verb, "EXIT") == 0 || strcmp(cmd.verb, "QUIT") == 0) break;
        status = dispatch(&cmd, &registry, &journal);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
    }
    return 0;
}
