#include "common.h"

int main(void) {
    static Registry registry;
    static Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    Ops ops = {&registry, &journal};
    char input[2048];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_parse(input, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        if (parsed.blank) continue;
        Lines out;
        out.count = 0;
        bool stop = false;
        if (strcmp(parsed.command, "REGISTER") == 0) status = ops_register(&ops, &parsed, &out);
        else if (strcmp(parsed.command, "NOTE") == 0) status = ops_add_note(&ops, &parsed, &out);
        else if (strcmp(parsed.command, "UPDATE") == 0) status = ops_update(&ops, &parsed, &out);
        else if (strcmp(parsed.command, "REMOVE") == 0) status = ops_remove(&ops, &parsed, &out);
        else if (strcmp(parsed.command, "SEARCH") == 0) status = srch_search(&registry, &parsed, &out);
        else if (strcmp(parsed.command, "REPORT") == 0) status = met_report(&registry, &parsed, &out);
        else if (strcmp(parsed.command, "ROLLBACK") == 0) status = ops_rollback(&ops, &parsed, &out);
        else if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) stop = true;
        else status = ST_UNKNOWN_COMMAND;
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        for (int i = 0; i < out.count; i++) printf("%s\n", out.lines[i]);
        if (stop) break;
    }
    return 0;
}
