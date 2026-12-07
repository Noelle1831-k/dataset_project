#include "common.h"

int main(void) {
    Registry reg;
    Journal journal;
    reg_init(&reg);
    memset(&journal, 0, sizeof(journal));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        if (lex_parse(line, &parsed) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed.verb[0] == '\0') continue;
        if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) break;
        StatusCode status = ST_BAD_ARG;
        if (strcmp(parsed.verb, "REGISTER") == 0 || strcmp(parsed.verb, "UPDATE") == 0 ||
            strcmp(parsed.verb, "DEFEAT") == 0) {
            jrn_record(&journal, &reg);
            if (strcmp(parsed.verb, "REGISTER") == 0) status = ops_register(&reg, &parsed);
            else if (strcmp(parsed.verb, "UPDATE") == 0) status = ops_update(&reg, &parsed);
            else status = ops_defeat(&reg, &parsed);
            if (status != ST_OK) jrn_drop(&journal);
        } else if (strcmp(parsed.verb, "INSPECT") == 0) {
            const char *keys[] = {"id"};
            if (!lex_exact(&parsed, keys, 1)) {
                printf("ERR SYNTAX\n");
                continue;
            }
            int64_t id = 0;
            if (lex_decode_int(lex_get(&parsed, "id"), &id) != ST_OK) {
                printf("ERR SYNTAX\n");
                continue;
            }
            Monster *monster = reg_find(&reg, id);
            if (monster == NULL) printf("ERR NOT_FOUND id=%" PRId64 "\n", id);
            else {
                char rendered[MAX_LINE];
                dom_line(monster, rendered, sizeof(rendered));
                printf("%s\n", rendered);
            }
            status = ST_OK;
        } else if (strcmp(parsed.verb, "FILTER") == 0) {
            status = srch_filter(&reg, &parsed);
        } else if (strcmp(parsed.verb, "ROLLBACK") == 0) {
            const char *keys[] = {"n"};
            int64_t count = 0;
            if (!lex_exact(&parsed, keys, 1) ||
                lex_decode_int(lex_get(&parsed, "n"), &count) != ST_OK) status = ST_BAD_ARG;
            else status = jrn_rollback(&journal, &reg, count);
        } else if (strcmp(parsed.verb, "REPORT") == 0) {
            if (parsed.count != 0) status = ST_BAD_ARG;
            else {
                met_report(&reg);
                status = ST_OK;
            }
        } else {
            printf("ERR UNKNOWN verb=%s\n", parsed.verb);
            status = ST_OK;
        }
        if (status == ST_BAD_ARG) printf("ERR SYNTAX\n");
    }
    return 0;
}
