#include "common.h"

static DomTask MAIN_POOL[REG_CAP];

static char *main_trim(char *text)
{
    char *end;
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text++;
    }
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return text;
}

static void main_emit_error(StatusCode rc)
{
    printf("ERR %s\n", dom_status_name(rc));
}

static StatusCode main_dispatch(const LexCommand *cmd, Registry *reg,
                                Journal *journal)
{
    const char *name = cmd->name;
    if (strcmp(name, "ADD") == 0) {
        return ops_add(reg, journal, cmd);
    }
    if (strcmp(name, "LOG") == 0) {
        return ops_log(reg, journal, cmd);
    }
    if (strcmp(name, "DONE") == 0) {
        return ops_done(reg, journal, cmd);
    }
    if (strcmp(name, "REMOVE") == 0) {
        return ops_remove(reg, journal, cmd);
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, cmd);
    }
    if (strcmp(name, "FILTER") == 0) {
        return srch_filter(reg, cmd, MAIN_POOL);
    }
    if (strcmp(name, "REPORT") == 0) {
        return met_report(reg, cmd);
    }
    return ST_UNKNOWN;
}

int main(void)
{
    Registry registry;
    Journal journal;
    char line[LEX_LINE_MAX];
    bool running = true;

    reg_init(&registry);
    jrn_init(&journal);
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        char *text = main_trim(line);
        LexCommand cmd;
        StatusCode rc;
        if (text[0] == '\0') {
            continue;
        }
        rc = lex_split(text, &cmd);
        if (rc != ST_OK) {
            main_emit_error(rc);
            continue;
        }
        if (strcmp(cmd.name, "EXIT") == 0 || strcmp(cmd.name, "QUIT") == 0) {
            running = false;
            continue;
        }
        rc = main_dispatch(&cmd, &registry, &journal);
        if (rc != ST_OK) {
            main_emit_error(rc);
        }
    }
    return 0;
}
