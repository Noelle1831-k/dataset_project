#include "common.h"

static StatusCode dispatch(Registry *reg, JournalLog *journal,
                           const LexLine *line, char *out, size_t cap, char *err)
{
    if (strcmp(line->command, "INIT") == 0) {
        return ops_init(reg, journal, line, out, cap, err);
    }
    if (strcmp(line->command, "DEPLOY") == 0) {
        return ops_deploy(reg, journal, line, out, cap, err);
    }
    if (strcmp(line->command, "MOVE") == 0) {
        return ops_move(reg, journal, line, out, cap, err);
    }
    if (strcmp(line->command, "ENGAGE") == 0) {
        return ops_engage(reg, journal, line, out, cap, err);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, line, out, cap, err);
    }
    if (strcmp(line->command, "FILTER") == 0) {
        return srch_filter(reg, line, out, cap, err);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return met_report(reg, line, out, cap, err);
    }
    lex_fail(err, "UNKNOWN_COMMAND");
    return ST_BAD_ARG;
}

int main(void)
{
    Registry reg;
    JournalLog *journal;
    char raw[1024];
    char out[OUT_CAP];
    char err[32];
    reg_init(&reg);
    journal = (JournalLog *)calloc(1, sizeof(JournalLog));
    if (journal == NULL) {
        printf("ERR INTERNAL\n");
        return 0;
    }
    jrn_init(journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        StatusCode status;
        if (lex_blank(raw)) {
            continue;
        }
        err[0] = '\0';
        if (lex_parse_line(raw, &line, err) != ST_OK) {
            printf("ERR %s\n", err[0] != '\0' ? err : "INTERNAL");
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 ||
            strcmp(line.command, "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        err[0] = '\0';
        status = dispatch(&reg, journal, &line, out, sizeof(out), err);
        if (status == ST_OK) {
            if (out[0] != '\0') {
                printf("%s\n", out);
            }
        } else {
            printf("ERR %s\n", err[0] != '\0' ? err : "INTERNAL");
        }
    }
    free(journal);
    return 0;
}
