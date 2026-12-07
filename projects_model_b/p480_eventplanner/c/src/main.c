#include "common.h"

typedef const char *(*Handler)(Registry *, Journal *, char[MAX_TOKENS][TOKEN_LEN], int);

static const char *call_recommend(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    (void)journal;
    return ops_recommend(reg, toks, ntok);
}

static const char *call_filter(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    (void)journal;
    return ops_filter(reg, toks, ntok);
}

static const char *call_report(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    (void)journal;
    return ops_report(reg, toks, ntok);
}

static const char *dispatch(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok, int *stop) {
    static const char *const names[] = {"REGISTER", "VENDOR", "RECOMMEND", "BOOK", "FILTER", "REPORT", "ROLLBACK"};
    static const Handler handlers[] = {ops_register, ops_vendor, call_recommend, ops_book,
                                       call_filter, call_report, ops_rollback};
    if (strcmp(toks[0], "EXIT") == 0 || strcmp(toks[0], "QUIT") == 0) { *stop = 1; return NULL; }
    for (int i = 0; i < 7; i++) if (strcmp(toks[0], names[i]) == 0) return handlers[i](reg, journal, toks, ntok);
    return "ERR CMD";
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char toks[MAX_TOKENS][TOKEN_LEN];
        int ntok = lex_split(line, toks);
        if (ntok == 0) continue;
        if (ntok < 0) { printf("ERR ARG\n"); continue; }
        int stop = 0;
        const char *err = dispatch(&registry, &journal, toks, ntok, &stop);
        if (err != NULL) printf("%s\n", err);
        if (stop) break;
    }
    return 0;
}
