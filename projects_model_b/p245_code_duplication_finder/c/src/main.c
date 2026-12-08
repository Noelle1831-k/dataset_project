#include "common.h"

static const char *status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_RANGE: return "ERR RANGE";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_DUPLICATE: return "ERR DUPLICATE";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_NO_SCAN: return "ERR NO_SCAN";
    }
    return "ERR SYNTAX";
}

static StatusCode dispatch(OpsEngine *ops, const char *verb, char **args,
                           int nargs, bool *stop) {
    *stop = false;
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    if (strcmp(verb, "REGISTER") == 0) return ops_register(ops, args, nargs);
    if (strcmp(verb, "UPDATE") == 0) return ops_update(ops, args, nargs);
    if (strcmp(verb, "REMOVE") == 0) return ops_remove(ops, args, nargs);
    if (strcmp(verb, "SCAN") == 0) return ops_scan(ops, args, nargs);
    if (strcmp(verb, "FILTER") == 0) return ops_filter(ops, args, nargs);
    if (strcmp(verb, "REPORT") == 0) return ops_report(ops, args, nargs);
    if (strcmp(verb, "ROLLBACK") == 0) return ops_rollback(ops, args, nargs);
    if (strcmp(verb, "METRICS") == 0) return ops_metrics(ops, args, nargs);
    return ST_SYNTAX;
}

int main(void) {
    Registry *reg = (Registry *)calloc(1, sizeof(Registry));
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    OpsEngine *ops = ops_create(reg, journal);
    if (reg == NULL || journal == NULL || ops == NULL) {
        ops_destroy(ops);
        free(reg);
        free(journal);
        return 1;
    }
    reg_init(reg);
    jrn_init(journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *newline = strchr(line, '\n');
        if (newline != NULL) *newline = '\0';
        const size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\r') line[len - 1] = '\0';
        WordList words;
        if (!lex_tokenize(line, &words)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (words.count == 0) continue;
        bool stop = false;
        const StatusCode status = dispatch(ops, words.items[0], words.items + 1,
                                           words.count - 1, &stop);
        if (status != ST_OK) printf("%s\n", status_text(status));
        if (stop) break;
    }
    ops_destroy(ops);
    free(reg);
    free(journal);
    return 0;
}
