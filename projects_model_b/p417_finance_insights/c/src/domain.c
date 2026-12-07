#include "common.h"

StatusCode dom_build_account(const char *id, const char *name, Account *out) {
    if (!lex_ident(id) || !lex_label(name)) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    strcpy(out->account_id, id);
    strcpy(out->name, name);
    out->active = true;
    return ST_OK;
}

StatusCode dom_build_txn(const char *id, const char *account, const char *amount_text,
                         const char *category, const char *kind_text, Txn *out) {
    int64_t amount = 0;
    char kind[16];
    if (!lex_ident(id) || !lex_ident(account)) return ST_BAD_ARG;
    if (!lex_parse_i64(amount_text, 1, 1000000000, &amount)) return ST_BAD_AMOUNT;
    if (!lex_label(category)) return ST_BAD_ARG;
    if (!lex_kind(kind_text, kind)) return ST_BAD_KIND;
    memset(out, 0, sizeof(*out));
    strcpy(out->txn_id, id);
    strcpy(out->account_id, account);
    strcpy(out->category, category);
    for (size_t i = 0; out->category[i] != '\0'; i++) {
        out->category[i] = (char)tolower((unsigned char)out->category[i]);
    }
    out->amount = amount;
    out->kind = strcmp(kind, "income") == 0 ? KIND_INCOME : KIND_EXPENSE;
    out->active = true;
    return ST_OK;
}

int64_t dom_delta(const Txn *txn) {
    return txn->kind == KIND_INCOME ? txn->amount : -txn->amount;
}
