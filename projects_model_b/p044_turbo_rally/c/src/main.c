#include "common.h"

static StatusCode dispatch(const char *command, const ParamList *params,
                           Registry *reg, Journal *journal, OutBuf *out)
{
    if (strcmp(command, "QUIT") == 0 || strcmp(command, "EXIT") == 0) {
        return params->count == 0 ? ST_OK : ST_SYNTAX;
    }
    if (strcmp(command, "REGISTER") == 0) return ops_register(reg, journal, params, out);
    if (strcmp(command, "TUNE") == 0) return ops_tune(reg, journal, params, out);
    if (strcmp(command, "RUN") == 0) return ops_run(reg, journal, params, out);
    if (strcmp(command, "QUERY") == 0) return search_query(reg, params, out);
    if (strcmp(command, "LEADERBOARD") == 0) return search_leaderboard(reg, params, out);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(journal, params, out);
    if (strcmp(command, "REPORT") == 0) {
        if (params->count != 1 || strcmp(params->items[0].key, "id") != 0) return ST_BAD_KEY;
        char id[ID_SIZE];
        StatusCode code = lex_id(params->items[0].value, id, sizeof(id));
        if (code != ST_OK) return code;
        Vehicle *car = reg_find(reg, id);
        if (car == NULL) return ST_UNKNOWN_ID;
        met_report(reg, car, out);
        return ST_OK;
    }
    return ST_UNKNOWN_CMD;
}

int main(void)
{
    Registry reg;
    Journal journal;
    reg_init(&reg);
    if (jrn_init(&journal, &reg) != ST_OK) {
        fprintf(stderr, "journal allocation failed\n");
        reg_free(&reg);
        return 1;
    }
    char line[512];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        bool blank = true;
        for (const char *p = line; *p != '\0'; ++p) {
            if (!isspace((unsigned char)*p)) {
                blank = false;
                break;
            }
        }
        if (blank) continue;
        char command[16];
        ParamList params;
        StatusCode code = lex_parse(line, command, &params);
        OutBuf out;
        out_init(&out);
        if (code == ST_OK) {
            code = dispatch(command, &params, &reg, &journal, &out);
        }
        if (code != ST_OK) {
            printf("ERR %s\n", st_code_name(code));
            continue;
        }
        if (strcmp(command, "QUIT") == 0 || strcmp(command, "EXIT") == 0) {
            stop = true;
        }
        if (out.len > 0) {
            fputs(out.data, stdout);
        }
    }
    jrn_free(&journal);
    reg_free(&reg);
    return 0;
}
