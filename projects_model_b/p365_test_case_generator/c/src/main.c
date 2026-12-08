#include "common.h"

static const char *const EMPTY_KEYS[] = {NULL};

static StatusCode dispatch(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out) {
    if (strcmp(parsed->command, "DEFINE") == 0) return ops_define(parsed, reg, journal, out);
    if (strcmp(parsed->command, "UPDATE") == 0) return ops_update(parsed, reg, journal, out);
    if (strcmp(parsed->command, "REMOVE") == 0) return ops_remove(parsed, reg, journal, out);
    if (strcmp(parsed->command, "ROLLBACK") == 0) return ops_rollback(parsed, reg, journal, out);
    if (strcmp(parsed->command, "FILTER") == 0) return srch_filter(reg, parsed, out);
    if (strcmp(parsed->command, "RANK") == 0) return srch_rank(reg, parsed, out);
    if (strcmp(parsed->command, "REPORT") == 0) {
        StatusCode status = lex_require_exact(parsed, EMPTY_KEYS, 0);
        return status == ST_OK ? met_report(reg, out) : status;
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry reg;
    Journal journal;
    reg_init(&reg);
    jrn_init(&journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        bool present = false;
        StatusCode status = lex_parse(line, &parsed, &present);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
            continue;
        }
        if (!present) continue;
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            status = lex_require_exact(&parsed, EMPTY_KEYS, 0);
            if (status != ST_OK) printf("ERR %s\n", st_text(status));
            else break;
            continue;
        }
        LineBuf out;
        lb_init(&out);
        status = dispatch(&parsed, &reg, &journal, &out);
        if (status == ST_OK) lb_print(&out);
        else printf("ERR %s\n", st_text(status));
        lb_free(&out);
    }
    jrn_free(&journal);
    reg_free(&reg);
    return 0;
}
