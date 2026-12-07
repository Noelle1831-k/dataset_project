#include "common.h"

static void ops_copy(char *dst, size_t cap, const char *src) {
    (void)snprintf(dst, cap, "%s", src);
}

void ops_fail(const char *code, const char *detail) {
    printf("ERR %s %s\n", code, detail);
}

void ops_failf(const char *code, const char *fmt, ...) {
    char buffer[256];
    va_list args;
    va_start(args, fmt);
    (void)vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    printf("ERR %s %s\n", code, buffer);
}

static const char *ops_first_unknown(const Token *tok, const char *const *allowed, int count) {
    int index;
    int inner;
    for (index = 0; index < tok->kv_count; index += 1) {
        bool known = false;
        for (inner = 0; inner < count; inner += 1) {
            if (strcmp(tok->kv[index].key, allowed[inner]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return tok->kv[index].key;
        }
    }
    return NULL;
}

void ops_register(Registry *reg, Journal *jrn, const Token *tok) {
    static const char *const allowed[] = {"id", "name", "tier", "category", "spend"};
    const char *bad;
    const char *vid;
    const char *tier_text;
    const char *spend_text;
    int64_t tier_value = 0;
    int64_t spend_value = 0;
    Vendor vendor;
    int index;
    if (tok->pos_count != 0) {
        ops_fail("SYNTAX", "register takes key=value fields only");
        return;
    }
    bad = ops_first_unknown(tok, allowed, 5);
    if (bad != NULL) {
        ops_failf("ARG", "unknown field %s", bad);
        return;
    }
    for (index = 0; index < 5; index += 1) {
        if (!tok_has(tok, allowed[index])) {
            ops_failf("ARG", "missing %s", allowed[index]);
            return;
        }
    }
    vid = tok_kv(tok, "id");
    if (!lex_valid_ident(vid, DOM_MAX_ID)) {
        ops_fail("ARG", "invalid id");
        return;
    }
    if (!lex_valid_cell(tok_kv(tok, "name"), DOM_MAX_NAME)) {
        ops_fail("ARG", "invalid name");
        return;
    }
    if (!lex_valid_cell(tok_kv(tok, "category"), DOM_MAX_CATEGORY)) {
        ops_fail("ARG", "invalid category");
        return;
    }
    tier_text = tok_kv(tok, "tier");
    if (!lex_decode_int(tier_text, DOM_TIER_MIN, DOM_TIER_MAX, &tier_value)) {
        ops_fail("RANGE", "tier out of range");
        return;
    }
    spend_text = tok_kv(tok, "spend");
    if (!lex_decode_int(spend_text, 0, DOM_SPEND_MAX, &spend_value)) {
        ops_fail("RANGE", "spend out of range");
        return;
    }
    if (reg_has(reg, vid)) {
        ops_failf("DUPLICATE", "id %s", vid);
        return;
    }
    jrn_record(jrn, "REGISTER", reg);
    dom_init(&vendor);
    ops_copy(vendor.vid, VID_LEN, vid);
    ops_copy(vendor.name, VNAME_LEN, tok_kv(tok, "name"));
    ops_copy(vendor.category, VCAT_LEN, tok_kv(tok, "category"));
    vendor.tier = (int)tier_value;
    vendor.spend = spend_value;
    vendor.seq = reg_next_seq(reg);
    reg_insert(reg, &vendor);
    printf("OK REGISTER id=%s tier=%" PRId64 " spend=%" PRId64 " status=%s\n", vid,
           tier_value, spend_value, vendor.status);
}

void ops_update(Registry *reg, Journal *jrn, const Token *tok) {
    static const char *const allowed[] = {"name", "tier", "category", "spend", "status",
                                          "reason"};
    const char *vid;
    const char *value;
    const char *bad;
    Vendor *vendor;
    char name[VNAME_LEN];
    char category[VCAT_LEN];
    char status[VSTAT_LEN];
    int tier;
    int64_t spend;
    int changes = 0;
    if (tok->pos_count != 1) {
        ops_fail("SYNTAX", "update needs exactly one id");
        return;
    }
    vid = tok->pos[0];
    if (tok->kv_count == 0) {
        ops_fail("ARG", "no fields supplied");
        return;
    }
    bad = ops_first_unknown(tok, allowed, 6);
    if (bad != NULL) {
        ops_failf("ARG", "unknown field %s", bad);
        return;
    }
    vendor = reg_get(reg, vid);
    if (vendor == NULL) {
        ops_failf("NOT_FOUND", "id %s", vid);
        return;
    }
    ops_copy(name, VNAME_LEN, vendor->name);
    ops_copy(category, VCAT_LEN, vendor->category);
    ops_copy(status, VSTAT_LEN, vendor->status);
    tier = vendor->tier;
    spend = vendor->spend;
    value = tok_kv(tok, "name");
    if (value != NULL) {
        if (!lex_valid_cell(value, DOM_MAX_NAME)) {
            ops_fail("ARG", "invalid name");
            return;
        }
        ops_copy(name, VNAME_LEN, value);
        changes += 1;
    }
    value = tok_kv(tok, "tier");
    if (value != NULL) {
        int64_t decoded = 0;
        if (!lex_decode_int(value, DOM_TIER_MIN, DOM_TIER_MAX, &decoded)) {
            ops_fail("RANGE", "tier out of range");
            return;
        }
        tier = (int)decoded;
        changes += 1;
    }
    value = tok_kv(tok, "category");
    if (value != NULL) {
        if (!lex_valid_cell(value, DOM_MAX_CATEGORY)) {
            ops_fail("ARG", "invalid category");
            return;
        }
        ops_copy(category, VCAT_LEN, value);
        changes += 1;
    }
    value = tok_kv(tok, "spend");
    if (value != NULL) {
        int64_t decoded = 0;
        if (!lex_decode_int(value, 0, DOM_SPEND_MAX, &decoded)) {
            ops_fail("RANGE", "spend out of range");
            return;
        }
        spend = decoded;
        changes += 1;
    }
    if (tok_has(tok, "reason") && !tok_has(tok, "status")) {
        ops_fail("ARG", "reason without status");
        return;
    }
    value = tok_kv(tok, "status");
    if (value != NULL) {
        const char *reason;
        if (!dom_valid_status(value)) {
            ops_fail("ARG", "unknown status");
            return;
        }
        ops_copy(status, VSTAT_LEN, value);
        if (strcmp(status, DOM_STATUS_SUSPENDED) == 0) {
            reason = tok_kv(tok, "reason");
            if (reason == NULL || strlen(reason) < 3) {
                ops_fail("POLICY", "suspension requires reason");
                return;
            }
        }
        changes += 1;
    }
    if (changes == 0) {
        ops_fail("ARG", "no effective change");
        return;
    }
    jrn_record(jrn, "UPDATE", reg);
    ops_copy(vendor->name, VNAME_LEN, name);
    vendor->tier = tier;
    ops_copy(vendor->category, VCAT_LEN, category);
    reg_respend(reg, vendor, spend);
    reg_restatus(reg, vendor, status);
    printf("OK UPDATE id=%s fields=%d status=%s perf=%" PRId64 " risk=%" PRId64 "\n", vid,
           changes, vendor->status, dom_perf(vendor), dom_risk(vendor));
}

void ops_remove(Registry *reg, Journal *jrn, const Token *tok) {
    const char *vid;
    if (tok->pos_count != 1 || tok->kv_count != 0) {
        ops_fail("SYNTAX", "remove needs exactly one id");
        return;
    }
    vid = tok->pos[0];
    if (!reg_has(reg, vid)) {
        ops_failf("NOT_FOUND", "id %s", vid);
        return;
    }
    jrn_record(jrn, "REMOVE", reg);
    reg_drop(reg, vid);
    printf("OK REMOVE id=%s remaining=%d\n", vid, reg_count(reg));
}

void ops_rate(Registry *reg, Journal *jrn, const Token *tok) {
    static const char *const allowed[] = {"score"};
    const char *vid;
    const char *bad;
    const char *value;
    Vendor *vendor;
    int64_t score = 0;
    const char *next;
    int alerts = 0;
    if (tok->pos_count != 1) {
        ops_fail("SYNTAX", "rate needs exactly one id");
        return;
    }
    vid = tok->pos[0];
    bad = ops_first_unknown(tok, allowed, 1);
    if (bad != NULL) {
        ops_failf("ARG", "unknown field %s", bad);
        return;
    }
    value = tok_kv(tok, "score");
    if (value == NULL) {
        ops_fail("ARG", "missing score");
        return;
    }
    if (!lex_decode_int(value, 0, DOM_SCORE_MAX, &score)) {
        ops_fail("RANGE", "score out of range");
        return;
    }
    vendor = reg_get(reg, vid);
    if (vendor == NULL) {
        ops_failf("NOT_FOUND", "id %s", vid);
        return;
    }
    if (dom_rating_blocked(vendor->status)) {
        ops_fail("POLICY", "vendor suspended");
        return;
    }
    jrn_record(jrn, "RATE", reg);
    dom_push_score(vendor, (int)score);
    {
        char before[VSTAT_LEN];
        ops_copy(before, VSTAT_LEN, vendor->status);
        next = dom_next_status(before, (int)score, vendor->spend, vendor->scores,
                               vendor->score_count);
        reg_restatus(reg, vendor, next);
        if (score < 40) {
            alerts += 1;
        }
        if (strcmp(next, before) != 0 && strcmp(next, DOM_STATUS_PROBATION) == 0) {
            alerts += 1;
        }
        if (strcmp(next, before) != 0 && strcmp(next, DOM_STATUS_SUSPENDED) == 0) {
            alerts += 1;
        }
        printf("OK RATE id=%s score=%" PRId64 " perf=%" PRId64 " status=%s alerts=%d\n", vid,
               score, dom_perf(vendor), vendor->status, alerts);
        if (score < 40) {
            printf("ALERT LOW_SCORE id=%s score=%" PRId64 "\n", vid, score);
        }
        if (strcmp(next, before) != 0 && strcmp(next, DOM_STATUS_PROBATION) == 0) {
            printf("ALERT PROBATION id=%s perf=%" PRId64 "\n", vid, dom_perf(vendor));
        }
        if (strcmp(next, before) != 0 && strcmp(next, DOM_STATUS_SUSPENDED) == 0) {
            printf("ALERT SUSPENDED id=%s spend=%" PRId64 "\n", vid, vendor->spend);
        }
    }
}

void ops_rollback(Registry *reg, Journal *jrn, const Token *tok) {
    static const char *const allowed[] = {"n"};
    const char *value;
    const char *bad;
    int64_t steps = 0;
    Snapshot snapshot;
    int count;
    if (tok->pos_count != 0) {
        ops_fail("SYNTAX", "rollback takes n only");
        return;
    }
    bad = ops_first_unknown(tok, allowed, 1);
    if (bad != NULL) {
        ops_failf("ARG", "unknown field %s", bad);
        return;
    }
    value = tok_kv(tok, "n");
    if (value == NULL) {
        ops_fail("ARG", "missing n");
        return;
    }
    if (!lex_decode_int(value, 1, 10000, &steps)) {
        ops_fail("RANGE", "n out of range");
        return;
    }
    if (!jrn_can_rollback(jrn, (int)steps)) {
        ops_failf("ROLLBACK", "only %d snapshots available", jrn_depth(jrn));
        return;
    }
    snapshot.items = NULL;
    snapshot.count = 0;
    count = jrn_rollback(jrn, (int)steps, &snapshot);
    reg_restore(reg, &snapshot);
    printf("OK ROLLBACK steps=%d vendors=%d\n", count, reg_count(reg));
}
