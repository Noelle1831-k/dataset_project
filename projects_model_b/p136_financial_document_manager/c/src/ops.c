#include "common.h"

void ops_register(Registry *reg, JournalLog *journal, char **args, int argc,
                  char *out, size_t out_size) {
    if (argc != 5) {
        snprintf(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t amount = 0, retention = 0, security = 0;
    bool numbers = lex_amount(args[2], &amount) &&
                   lex_retention(args[3], &retention) &&
                   lex_security(args[4], &security);
    if (!lex_id(args[0]) || !lex_category(args[1])) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    if (!numbers) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (reg_find(reg, args[0]) != NULL) {
        snprintf(out, out_size, "ERR EXISTS");
        return;
    }
    Document doc;
    if (dom_build(args[0], args[1], amount, retention, security, &doc) != ST_OK) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    jrn_record(journal, reg);
    reg_insert(reg, &doc);
    snprintf(out, out_size,
             "OK REGISTERED %s amount=%" PRId64 " retention=%" PRId64 " security=%" PRId64,
             args[0], amount, retention, security);
}

void ops_update(Registry *reg, JournalLog *journal, char **args, int argc,
                char *out, size_t out_size) {
    if (argc != 4) {
        snprintf(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t amount = 0, retention = 0, security = 0;
    bool numbers = lex_amount(args[1], &amount) &&
                   lex_retention(args[2], &retention) &&
                   lex_security(args[3], &security);
    if (!lex_id(args[0])) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    if (!numbers) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    const Document *current = reg_find(reg, args[0]);
    if (current == NULL) {
        snprintf(out, out_size, "ERR NOT_FOUND");
        return;
    }
    Document revised;
    if (dom_revise(current, amount, retention, security, &revised) != ST_OK) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    jrn_record(journal, reg);
    reg_replace(reg, &revised);
    snprintf(out, out_size, "OK UPDATED %s version=%" PRId64, args[0], revised.version);
}

void ops_remove(Registry *reg, JournalLog *journal, char **args, int argc,
                char *out, size_t out_size) {
    if (argc != 1) {
        snprintf(out, out_size, "ERR SYNTAX");
        return;
    }
    if (!lex_id(args[0])) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    if (reg_find(reg, args[0]) == NULL) {
        snprintf(out, out_size, "ERR NOT_FOUND");
        return;
    }
    jrn_record(journal, reg);
    reg_remove(reg, args[0]);
    snprintf(out, out_size, "OK REMOVED %s", args[0]);
}

void ops_rollback(Registry *reg, JournalLog *journal, char **args, int argc,
                  char *out, size_t out_size) {
    if (argc != 1) {
        snprintf(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t steps = 0;
    if (!lex_steps(args[0], &steps)) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (jrn_depth(journal) == 0) {
        snprintf(out, out_size, "ERR EMPTY");
        return;
    }
    int applied = jrn_rollback(journal, reg, steps);
    snprintf(out, out_size, "OK ROLLBACK applied=%d documents=%d", applied, reg_count(reg));
}
