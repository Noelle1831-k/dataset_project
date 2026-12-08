#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    Planner planner;
    reg_init(&registry);
    if (!jrn_init(&journal)) {
        fprintf(stderr, "journal allocation failed\n");
        return 1;
    }
    plan_init(&planner, &registry, &journal);
    char buffer[2048];
    while (fgets(buffer, sizeof buffer, stdin) != NULL) {
        bool blank = true;
        for (const char *scan = buffer; *scan != '\0'; scan++) {
            if (!isspace((unsigned char)*scan)) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        LexLine line;
        StatusCode st = lex_parse(buffer, &line);
        if (st == ST_EMPTY) {
            continue;
        }
        if (st != ST_OK) {
            printf("ERR %s\n", lex_status_name(st));
            continue;
        }
        if (strcmp(line.cmd, "EXIT") == 0 || strcmp(line.cmd, "QUIT") == 0) {
            break;
        }
        st = plan_dispatch(&planner, &line);
        if (st != ST_OK) {
            printf("ERR %s\n", lex_status_name(st));
        }
    }
    jrn_free(&journal);
    return 0;
}
