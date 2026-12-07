#include "common.h"

static const char *const ACCOUNT_KEYS[4] = {"id", "name", "type", "open"};
static const char *const BUDGET_KEYS[2] = {"cat", "limit"};
static const char *const ENTRY_KEYS[6] = {"id", "acct", "kind", "cat", "amt", "day"};
static const char *const GOAL_KEYS[4] = {"id", "name", "target", "by"};
static const char *const FUND_KEYS[2] = {"goal", "amt"};
static const char *const REMOVE_KEYS[2] = {"id", "kind"};
static const char *const ROLLBACK_KEYS[1] = {"n"};

static void check_budget(OperationEngine *engine, const char *cat, Response *resp)
{
    Budget *budget = reg_find_budget(engine->registry, cat);
    if (budget == NULL) {
        return;
    }
    long long spend = reg_category_spend(engine->registry, cat);
    if (spend <= budget->limit) {
        return;
    }
    long long util = dom_util_bp(spend, budget->limit);
    met_respond(resp, "ALERT BUDGET_EXCEEDED cat=%s spend=%lld limit=%lld util_bp=%lld",
                cat, spend, budget->limit, util);
}

static StatusCode do_account(OperationEngine *engine, const TokenList *tokens,
                             Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, ACCOUNT_KEYS, 4, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, ACCOUNT_KEYS, 3);
    if (st != ST_OK) {
        return st;
    }
    char id[DOM_NAME_MAX + 1];
    char name[DOM_NAME_MAX + 1];
    if (lex_decode_name(lex_pair(&pairs, "id"), id) != ST_OK ||
        lex_decode_name(lex_pair(&pairs, "name"), name) != ST_OK) {
        return ST_BAD_ARG;
    }
    int type = 0;
    if (lex_decode_choice(lex_pair(&pairs, "type"), DOM_ACCOUNT_TYPES, 4, &type) != ST_OK) {
        return ST_BAD_ARG;
    }
    long long opened = 0;
    const char *open_text = lex_pair(&pairs, "open");
    if (open_text != NULL && lex_decode_int(open_text, 0, MAX_DAY, &opened) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find_account(engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    JournalRecord record;
    reg_capture(engine->registry, TBL_ACCOUNTS, id, &record);
    jrn_record(engine->journal, &record);
    Account account;
    dom_make_account(&account, id, name, type, opened);
    st = reg_add_account(engine->registry, &account);
    if (st == ST_OK) {
        met_respond(resp, "OK ACCOUNT id=%s name=%s type=%s", id, name,
                    DOM_ACCOUNT_TYPES[type]);
    }
    return st;
}

static StatusCode do_budget(OperationEngine *engine, const TokenList *tokens,
                            Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, BUDGET_KEYS, 2, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, BUDGET_KEYS, 2);
    if (st != ST_OK) {
        return st;
    }
    char cat[DOM_NAME_MAX + 1];
    long long limit = 0;
    if (lex_decode_name(lex_pair(&pairs, "cat"), cat) != ST_OK ||
        lex_decode_int(lex_pair(&pairs, "limit"), 1, MAX_CENTS, &limit) != ST_OK) {
        return ST_BAD_ARG;
    }
    JournalRecord record;
    reg_capture(engine->registry, TBL_BUDGETS, cat, &record);
    jrn_record(engine->journal, &record);
    Budget budget;
    dom_make_budget(&budget, cat, limit);
    st = reg_put_budget(engine->registry, &budget);
    if (st == ST_OK) {
        met_respond(resp, "OK BUDGET cat=%s limit=%lld", cat, limit);
    }
    return st;
}

static StatusCode do_entry(OperationEngine *engine, const TokenList *tokens,
                           Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, ENTRY_KEYS, 6, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, ENTRY_KEYS, 6);
    if (st != ST_OK) {
        return st;
    }
    char id[DOM_NAME_MAX + 1];
    char acct[DOM_NAME_MAX + 1];
    char cat[DOM_NAME_MAX + 1];
    int kind = 0;
    long long amt = 0;
    long long day = 0;
    if (lex_decode_name(lex_pair(&pairs, "id"), id) != ST_OK ||
        lex_decode_name(lex_pair(&pairs, "acct"), acct) != ST_OK ||
        lex_decode_choice(lex_pair(&pairs, "kind"), DOM_ENTRY_KINDS, 2, &kind) != ST_OK ||
        lex_decode_name(lex_pair(&pairs, "cat"), cat) != ST_OK ||
        lex_decode_int(lex_pair(&pairs, "amt"), 1, MAX_CENTS, &amt) != ST_OK ||
        lex_decode_int(lex_pair(&pairs, "day"), 0, MAX_DAY, &day) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find_entry(engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg_find_account(engine->registry, acct) == NULL) {
        return ST_NOT_FOUND;
    }
    JournalRecord record;
    reg_capture(engine->registry, TBL_ENTRIES, id, &record);
    jrn_record(engine->journal, &record);
    Entry entry;
    dom_make_entry(&entry, id, acct, kind, cat, amt, day);
    st = reg_add_entry(engine->registry, &entry);
    if (st != ST_OK) {
        return st;
    }
    met_respond(resp, "OK ENTRY id=%s kind=%s amt=%lld cat=%s day=%lld", id,
                DOM_ENTRY_KINDS[kind], amt, cat, day);
    if (kind == DOM_EXPENSE) {
        check_budget(engine, cat, resp);
    }
    return ST_OK;
}

static StatusCode do_goal(OperationEngine *engine, const TokenList *tokens,
                          Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, GOAL_KEYS, 4, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, GOAL_KEYS, 4);
    if (st != ST_OK) {
        return st;
    }
    char id[DOM_NAME_MAX + 1];
    char name[DOM_NAME_MAX + 1];
    long long target = 0;
    long long deadline = 0;
    if (lex_decode_name(lex_pair(&pairs, "id"), id) != ST_OK ||
        lex_decode_name(lex_pair(&pairs, "name"), name) != ST_OK ||
        lex_decode_int(lex_pair(&pairs, "target"), 1, MAX_CENTS, &target) != ST_OK ||
        lex_decode_int(lex_pair(&pairs, "by"), 0, MAX_DAY, &deadline) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find_goal(engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    JournalRecord record;
    reg_capture(engine->registry, TBL_GOALS, id, &record);
    jrn_record(engine->journal, &record);
    Goal goal;
    dom_make_goal(&goal, id, name, target, deadline);
    st = reg_add_goal(engine->registry, &goal);
    if (st == ST_OK) {
        met_respond(resp, "OK GOAL id=%s target=%lld by=%lld", id, target, deadline);
    }
    return st;
}

static StatusCode do_fund(OperationEngine *engine, const TokenList *tokens,
                          Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, FUND_KEYS, 2, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, FUND_KEYS, 2);
    if (st != ST_OK) {
        return st;
    }
    char goal_id[DOM_NAME_MAX + 1];
    long long amount = 0;
    if (lex_decode_name(lex_pair(&pairs, "goal"), goal_id) != ST_OK ||
        lex_decode_int(lex_pair(&pairs, "amt"), 1, MAX_CENTS, &amount) != ST_OK) {
        return ST_BAD_ARG;
    }
    Goal *goal = reg_find_goal(engine->registry, goal_id);
    if (goal == NULL) {
        return ST_NOT_FOUND;
    }
    bool was_met = dom_goal_met(goal);
    JournalRecord record;
    reg_capture(engine->registry, TBL_GOALS, goal_id, &record);
    jrn_record(engine->journal, &record);
    goal->funded += amount;
    long long progress = dom_util_bp(goal->funded, goal->target);
    met_respond(resp, "OK FUND goal=%s amt=%lld funded=%lld progress_bp=%lld", goal_id,
                amount, goal->funded, progress);
    if (!was_met && dom_goal_met(goal)) {
        met_respond(resp, "ALERT GOAL_MET id=%s funded=%lld target=%lld", goal_id,
                    goal->funded, goal->target);
    }
    return ST_OK;
}

static StatusCode do_remove(OperationEngine *engine, const TokenList *tokens,
                            Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, REMOVE_KEYS, 2, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, REMOVE_KEYS, 2);
    if (st != ST_OK) {
        return st;
    }
    char entity_id[DOM_NAME_MAX + 1];
    int kind = 0;
    if (lex_decode_name(lex_pair(&pairs, "id"), entity_id) != ST_OK ||
        lex_decode_choice(lex_pair(&pairs, "kind"), DOM_REMOVE_KINDS, 3, &kind) != ST_OK) {
        return ST_BAD_ARG;
    }
    int table = kind == 0 ? TBL_ACCOUNTS : (kind == 1 ? TBL_ENTRIES : TBL_GOALS);
    JournalRecord record;
    reg_capture(engine->registry, table, entity_id, &record);
    if (!record.has_snapshot) {
        return ST_NOT_FOUND;
    }
    jrn_record(engine->journal, &record);
    st = reg_remove_any(engine->registry, table, entity_id);
    if (st == ST_OK) {
        met_respond(resp, "OK REMOVE kind=%s id=%s", DOM_REMOVE_KINDS[kind], entity_id);
    }
    return st;
}

static StatusCode do_rollback(OperationEngine *engine, const TokenList *tokens,
                              Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, ROLLBACK_KEYS, 1, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, ROLLBACK_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    long long requested = 0;
    if (lex_decode_int(lex_pair(&pairs, "n"), 1, 1000000000LL, &requested) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (jrn_depth(engine->journal) == 0) {
        return ST_EMPTY;
    }
    long long undone = jrn_rollback(engine->journal, requested);
    met_respond(resp, "ROLLBACK undone=%lld requested=%lld journal=%d", undone,
                requested, jrn_depth(engine->journal));
    return ST_OK;
}

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal)
{
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode ops_apply(OperationEngine *engine, const char *command,
                     const TokenList *tokens, Response *resp)
{
    if (strcmp(command, "ACCOUNT") == 0) {
        return do_account(engine, tokens, resp);
    }
    if (strcmp(command, "BUDGET") == 0) {
        return do_budget(engine, tokens, resp);
    }
    if (strcmp(command, "ENTRY") == 0) {
        return do_entry(engine, tokens, resp);
    }
    if (strcmp(command, "GOAL") == 0) {
        return do_goal(engine, tokens, resp);
    }
    if (strcmp(command, "FUND") == 0) {
        return do_fund(engine, tokens, resp);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return do_remove(engine, tokens, resp);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return do_rollback(engine, tokens, resp);
    }
    return ST_BAD_SYNTAX;
}
