#include "common.h"

static const char *const kRegisterKeys[5] = {"id", "rep", "region", "amount", "units"};
static const char *const kIdKeys[1] = {"id"};

StatusCode ops_register(Engine *engine, const Fields *fields, char *reply, size_t cap) {
    Deal deal;
    Registry saved;
    StatusCode status = lex_require(fields, kRegisterKeys, 5);
    if (status != ST_OK) {
        return status;
    }
    status = dom_build(fields, &deal);
    if (status != ST_OK) {
        return status;
    }
    reg_snapshot(&engine->registry, &saved);
    status = reg_add(&engine->registry, &deal);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, "REGISTER", deal.id, &saved);
    snprintf(reply, cap, "OK REGISTER %s", deal.id);
    return ST_OK;
}

StatusCode ops_close(Engine *engine, const Fields *fields, char *reply, size_t cap) {
    char deal_id[MAX_NAME + 1];
    Deal *deal = NULL;
    Registry saved;
    StatusCode status = lex_require(fields, kIdKeys, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_name(lex_value(fields, "id"), deal_id);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, deal_id, &deal);
    if (status != ST_OK) {
        return status;
    }
    status = dom_assert_status(deal, DEAL_OPEN);
    if (status != ST_OK) {
        return status;
    }
    reg_snapshot(&engine->registry, &saved);
    deal->status = DEAL_CLOSED;
    reg_credit(&engine->registry, deal);
    jrn_record(&engine->journal, "CLOSE", deal_id, &saved);
    snprintf(reply, cap, "OK CLOSE %s", deal_id);
    return ST_OK;
}

StatusCode ops_refund(Engine *engine, const Fields *fields, char *reply, size_t cap) {
    char deal_id[MAX_NAME + 1];
    Deal *deal = NULL;
    Registry saved;
    StatusCode status = lex_require(fields, kIdKeys, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_name(lex_value(fields, "id"), deal_id);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, deal_id, &deal);
    if (status != ST_OK) {
        return status;
    }
    status = dom_assert_status(deal, DEAL_CLOSED);
    if (status != ST_OK) {
        return status;
    }
    reg_snapshot(&engine->registry, &saved);
    deal->status = DEAL_REFUNDED;
    reg_debit(&engine->registry, deal);
    jrn_record(&engine->journal, "REFUND", deal_id, &saved);
    snprintf(reply, cap, "OK REFUND %s", deal_id);
    return ST_OK;
}

StatusCode ops_inspect(Engine *engine, const Fields *fields, char *reply, size_t cap) {
    char deal_id[MAX_NAME + 1];
    Deal *deal = NULL;
    StatusCode status = lex_require(fields, kIdKeys, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_name(lex_value(fields, "id"), deal_id);
    if (status != ST_OK) {
        return status;
    }
    deal = reg_find(&engine->registry, deal_id);
    if (deal == NULL) {
        return ST_NOT_FOUND;
    }
    met_format_deal(deal, reply, cap);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Fields *fields, char *reply, size_t cap) {
    Registry restored;
    int steps = 0;
    int undone = 0;
    int seq = 0;
    StatusCode status = jrn_parse_depth(fields, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(&engine->journal, steps, &restored, &undone, &seq);
    if (status != ST_OK) {
        return status;
    }
    reg_restore(&engine->registry, &restored);
    snprintf(reply, cap, "OK ROLLBACK undone=%d seq=%d", undone, seq);
    return ST_OK;
}
