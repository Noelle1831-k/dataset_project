#include "common.h"

static const char *status_text(StatusCode status) {
    if (status == ST_BAD_AMOUNT) return "BAD_AMOUNT";
    if (status == ST_BAD_KIND) return "BAD_KIND";
    return "BAD_ARG";
}

static void report_error(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static void lower_copy(char out[16], const char *text) {
    size_t length = strlen(text);
    if (length >= 16) length = 15;
    for (size_t i = 0; i < length; i++) out[i] = (char)tolower((unsigned char)text[i]);
    out[length] = '\0';
}

static void op_account(Engine *engine, int argc, char **argv) {
    Account account;
    if (!lex_arity("ACCOUNT", argc)) { printf("ERR SYNTAX\n"); return; }
    StatusCode status = dom_build_account(argv[0], argv[1], &account);
    if (status != ST_OK) { report_error(status); return; }
    if (!reg_add_account(engine->registry, &account)) { printf("ERR ACCOUNT_DUP\n"); return; }
    jrn_record_account(engine->journal, account.account_id);
    printf("OK ACCOUNT %s %s\n", account.account_id, account.name);
}

static void op_record(Engine *engine, int argc, char **argv) {
    Txn txn;
    if (!lex_arity("RECORD", argc)) { printf("ERR SYNTAX\n"); return; }
    StatusCode status = dom_build_txn(argv[0], argv[1], argv[2], argv[3], argv[4], &txn);
    if (status != ST_OK) { report_error(status); return; }
    Account *owner = reg_account(engine->registry, txn.account_id);
    if (owner == NULL) { printf("ERR ACCOUNT_NOT_FOUND\n"); return; }
    if (!reg_add_txn(engine->registry, &txn)) { printf("ERR TXN_DUP\n"); return; }
    jrn_record_txn(engine->journal, txn.txn_id);
    printf("OK RECORD %s %" PRId64 " %" PRId64 "\n", txn.txn_id, dom_delta(&txn),
           owner->income - owner->expense);
}

static void op_update(Engine *engine, int argc, char **argv) {
    int64_t amount = 0;
    char category[25];
    Txn *txn;
    if (!lex_arity("UPDATE", argc)) { printf("ERR SYNTAX\n"); return; }
    txn = reg_txn(engine->registry, argv[0]);
    if (!lex_parse_i64(argv[1], 1, 1000000000, &amount)) { printf("ERR BAD_AMOUNT\n"); return; }
    if (!lex_label(argv[2])) { printf("ERR BAD_ARG\n"); return; }
    if (txn == NULL) { printf("ERR TXN_NOT_FOUND\n"); return; }
    jrn_record_update(engine->journal, txn);
    strcpy(category, argv[2]);
    for (size_t i = 0; category[i] != '\0'; i++) category[i] = (char)tolower((unsigned char)category[i]);
    reg_revise_txn(engine->registry, txn->txn_id, amount, category);
    Account *owner = reg_account(engine->registry, txn->account_id);
    printf("OK UPDATE %s %" PRId64 " %" PRId64 "\n", txn->txn_id, dom_delta(txn),
           owner->income - owner->expense);
}

static void op_remove(Engine *engine, int argc, char **argv) {
    Txn saved, removed;
    if (!lex_arity("REMOVE", argc)) { printf("ERR SYNTAX\n"); return; }
    Txn *txn = reg_txn(engine->registry, argv[0]);
    if (txn == NULL) { printf("ERR TXN_NOT_FOUND\n"); return; }
    saved = *txn;
    jrn_record_remove(engine->journal, &saved);
    reg_remove_txn(engine->registry, saved.txn_id, &removed);
    Account *owner = reg_account(engine->registry, saved.account_id);
    printf("OK REMOVE %s %" PRId64 "\n", saved.txn_id, owner->income - owner->expense);
}

static void op_rollback(Engine *engine, int argc, char **argv) {
    int64_t steps = 0;
    if (!lex_arity("ROLLBACK", argc)) { printf("ERR SYNTAX\n"); return; }
    if (!lex_parse_i64(argv[0], 1, 1000000000, &steps)) { printf("ERR BAD_ARG\n"); return; }
    if (engine->journal->count == 0) { printf("ERR EMPTY_JOURNAL\n"); return; }
    if (steps > engine->journal->count) { printf("ERR BAD_ARG\n"); return; }
    int remaining = jrn_rollback(engine->journal, engine->registry, (int)steps);
    printf("OK ROLLBACK %" PRId64 " %d\n", steps, remaining);
}

static void op_filter(Engine *engine, int argc, char **argv) {
    Txn rows[MAX_TXNS];
    char kind_word[16];
    int stdout_count = 0;
    int kind = -1;
    int64_t low = 0, high = 0;
    if (!lex_arity("FILTER", argc)) { printf("ERR SYNTAX\n"); return; }
    Account *owner = reg_account(engine->registry, argv[0]);
    if (owner == NULL) { printf("ERR ACCOUNT_NOT_FOUND\n"); return; }
    lower_copy(kind_word, argv[1]);
    if (strcmp(kind_word, "all") != 0) {
        char canonical[16];
        if (!lex_kind(kind_word, canonical)) { printf("ERR BAD_KIND\n"); return; }
        kind = strcmp(canonical, "income") == 0 ? KIND_INCOME : KIND_EXPENSE;
    }
    if (!lex_parse_i64(argv[2], 0, 1000000000, &low) ||
        !lex_parse_i64(argv[3], 0, 1000000000, &high) || low > high) {
        printf("ERR BAD_RANGE\n");
        return;
    }
    int count = reg_txns_for(engine->registry, owner->account_id, rows, MAX_TXNS);
    stdout_count = srch_filter(rows, count, kind, low, high, rows, MAX_TXNS);
    srch_render_filter(rows, stdout_count);
}

static void op_report(Engine *engine, int argc, char **argv) {
    char mode[16];
    if (argc == 2) {
        lower_copy(mode, argv[0]);
        if (strcmp(mode, "top") == 0) {
            Account leaders[MAX_ACCOUNTS];
            int64_t limit = 0;
            if (!lex_parse_i64(argv[1], 1, 20, &limit)) { printf("ERR BAD_ARG\n"); return; }
            int count = reg_all_accounts(engine->registry, leaders, MAX_ACCOUNTS);
            int shown = srch_rank(leaders, count, (int)limit, leaders, MAX_ACCOUNTS);
            met_render_rankings(leaders, shown);
            return;
        }
        printf("ERR SYNTAX\n");
        return;
    }
    if (!lex_arity("REPORT", argc)) { printf("ERR SYNTAX\n"); return; }
    Account *owner = reg_account(engine->registry, argv[0]);
    if (owner == NULL) { printf("ERR ACCOUNT_NOT_FOUND\n"); return; }
    Txn rows[MAX_TXNS];
    int count = reg_txns_for(engine->registry, owner->account_id, rows, MAX_TXNS);
    met_render_report(owner, rows, count);
}

void ops_dispatch(Engine *engine, const char *command, int argc, char **argv) {
    if (strcmp(command, "ACCOUNT") == 0) op_account(engine, argc, argv);
    else if (strcmp(command, "RECORD") == 0) op_record(engine, argc, argv);
    else if (strcmp(command, "UPDATE") == 0) op_update(engine, argc, argv);
    else if (strcmp(command, "REMOVE") == 0) op_remove(engine, argc, argv);
    else if (strcmp(command, "ROLLBACK") == 0) op_rollback(engine, argc, argv);
    else if (strcmp(command, "FILTER") == 0) op_filter(engine, argc, argv);
    else if (strcmp(command, "REPORT") == 0) op_report(engine, argc, argv);
    else printf("ERR UNKNOWN\n");
}
