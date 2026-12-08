#include "common.h"

static Result ops_fail(StatusCode code) {
    Result result;
    memset(&result, 0, sizeof(result));
    result.code = code;
    return result;
}

static Result ops_ok(const char *text) {
    Result result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    result.code = ST_OK;
    snprintf(result.line, sizeof(result.line), "%s", text);
    return result;
}

Result ops_apply(Registry *reg, const Parsed *parsed, Journal *journal, bool record) {
    const char *cmd = parsed->cmd;
    char text[LINE_CAP];
    if (strcmp(cmd, "OPEN") == 0) {
        if (parsed->argc != 3) return ops_fail(ST_BAD_ARG);
        if (!lex_valid_id(parsed->args[0])) return ops_fail(ST_ID);
        if (!lex_valid_id(parsed->args[1])) return ops_fail(ST_REGION);
        int64_t cash;
        if (!lex_parse_i64(parsed->args[2], 10000, 1000000000, &cash)) {
            return ops_fail(ST_BAD_ARG);
        }
        Store store;
        dom_make_store(&store, parsed->args[0], parsed->args[1], cash);
        StatusCode code = reg_add(reg, &store);
        if (code != ST_OK) return ops_fail(code);
        if (record && journal != NULL) jrn_append(journal, parsed);
        snprintf(text, sizeof(text), "OK OPENED %s CASH=%" PRId64,
                 parsed->args[0], cash);
        return ops_ok(text);
    }
    if (strcmp(cmd, "BUY") == 0) {
        if (parsed->argc != 4) return ops_fail(ST_BAD_ARG);
        Store *store = reg_find(reg, parsed->args[0]);
        if (store == NULL) return ops_fail(ST_NOT_FOUND);
        if (!lex_valid_sku(parsed->args[1])) return ops_fail(ST_SKU);
        int64_t qty, cost;
        if (!lex_parse_i64(parsed->args[2], 1, 500, &qty) ||
            !lex_parse_i64(parsed->args[3], 1, 1000000, &cost)) {
            return ops_fail(ST_BAD_ARG);
        }
        Sku *item = dom_find_sku(store, parsed->args[1]);
        int64_t held = item == NULL ? 0 : item->qty;
        if (held + qty > MAX_STOCK) return ops_fail(ST_RANGE);
        if (item == NULL && store->item_count >= MAX_SKUS) return ops_fail(ST_CAPACITY);
        if (store->cash < qty * cost) return ops_fail(ST_FUNDS);
        dom_add_stock(store, parsed->args[1], qty, cost);
        if (record && journal != NULL) jrn_append(journal, parsed);
        snprintf(text, sizeof(text), "OK BOUGHT %s %s QTY=%" PRId64 " CASH=%" PRId64,
                 parsed->args[0], parsed->args[1], held + qty, store->cash);
        return ops_ok(text);
    }
    if (strcmp(cmd, "PRICE") == 0) {
        if (parsed->argc != 3) return ops_fail(ST_BAD_ARG);
        Store *store = reg_find(reg, parsed->args[0]);
        if (store == NULL) return ops_fail(ST_NOT_FOUND);
        Sku *item = dom_find_sku(store, parsed->args[1]);
        if (item == NULL) return ops_fail(ST_SKU);
        int64_t price;
        if (!lex_parse_i64(parsed->args[2], 1, 10000000, &price)) {
            return ops_fail(ST_PRICE);
        }
        item->price = price;
        if (record && journal != NULL) jrn_append(journal, parsed);
        snprintf(text, sizeof(text), "OK PRICED %s %s PRICE=%" PRId64,
                 parsed->args[0], parsed->args[1], price);
        return ops_ok(text);
    }
    if (strcmp(cmd, "CAMPAIGN") == 0) {
        if (parsed->argc != 4) return ops_fail(ST_BAD_ARG);
        Store *store = reg_find(reg, parsed->args[0]);
        if (store == NULL) return ops_fail(ST_NOT_FOUND);
        int64_t budget, lift, days;
        if (!lex_parse_i64(parsed->args[1], 100, 100000000, &budget) ||
            !lex_parse_i64(parsed->args[2], 0, 4000, &lift) ||
            !lex_parse_i64(parsed->args[3], 1, 30, &days)) {
            return ops_fail(ST_BAD_ARG);
        }
        if (store->cash < budget) return ops_fail(ST_FUNDS);
        store->cash -= budget;
        if (lift > store->lift_bps) store->lift_bps = lift;
        if (days > store->lift_days) store->lift_days = days;
        if (record && journal != NULL) jrn_append(journal, parsed);
        snprintf(text, sizeof(text),
                 "OK CAMPAIGN %s LIFT=%" PRId64 " DAYS=%" PRId64 " CASH=%" PRId64,
                 parsed->args[0], lift, days, store->cash);
        return ops_ok(text);
    }
    if (strcmp(cmd, "STEP") == 0) {
        if (parsed->argc != 1) return ops_fail(ST_BAD_ARG);
        int64_t days;
        if (!lex_parse_i64(parsed->args[0], 1, 30, &days)) return ops_fail(ST_BAD_ARG);
        int64_t revenue = 0;
        int64_t units = 0;
        Store *ordered[MAX_STORES];
        for (int64_t day = 0; day < days; ++day) {
            int count = reg_ordered(reg, ordered, MAX_STORES);
            for (int i = 0; i < count; ++i) {
                Store *store = ordered[i];
                int64_t sold_revenue, sold_units;
                dom_sell_day(store, &sold_revenue, &sold_units);
                revenue += sold_revenue;
                units += sold_units;
                store->days += 1;
                if (store->lift_days > 0) {
                    store->lift_days -= 1;
                    if (store->lift_days == 0) store->lift_bps = 0;
                }
            }
        }
        int64_t cash = 0;
        int count = reg_ordered(reg, ordered, MAX_STORES);
        for (int i = 0; i < count; ++i) cash += ordered[i]->cash;
        if (record && journal != NULL) jrn_append(journal, parsed);
        snprintf(text, sizeof(text),
                 "OK STEPPED DAYS=%" PRId64 " REVENUE=%" PRId64
                 " UNITS=%" PRId64 " CASH=%" PRId64,
                 days, revenue, units, cash);
        return ops_ok(text);
    }
    return ops_fail(ST_STATE);
}

bool ops_rebuild(Registry *reg, const JournalEntry *entries, int count) {
    reg_reset(reg);
    for (int i = 0; i < count; ++i) {
        Parsed parsed;
        memset(&parsed, 0, sizeof(parsed));
        snprintf(parsed.cmd, sizeof(parsed.cmd), "%s", entries[i].cmd);
        parsed.argc = entries[i].argc;
        for (int j = 0; j < entries[i].argc; ++j) {
            snprintf(parsed.args[j], sizeof(parsed.args[j]), "%s", entries[i].args[j]);
        }
        if (!ops_apply(reg, &parsed, NULL, false).ok) return false;
    }
    return true;
}
