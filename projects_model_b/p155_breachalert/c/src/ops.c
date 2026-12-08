#include "common.h"

static OpResult op_fail(const char *code) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = false;
    snprintf(result.error, sizeof(result.error), "%s", code);
    return result;
}

static OpResult op_ok(const char *command, const Finding *finding,
                      long long steps) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    result.command = command;
    if (finding != NULL) {
        result.finding = *finding;
    }
    result.steps = steps;
    return result;
}

static const char *op_apply(Finding *finding, const char *key,
                            const char *value) {
    if (strcmp(key, "asset") == 0) {
        if (!lex_is_alnum(value, 16)) {
            return "ASSET";
        }
        snprintf(finding->asset, sizeof(finding->asset), "%s", value);
        return NULL;
    }
    if (strcmp(key, "category") == 0) {
        if (!dom_valid_category(value)) {
            return "CATEGORY";
        }
        snprintf(finding->category, sizeof(finding->category), "%s", value);
        return NULL;
    }
    if (strcmp(key, "status") == 0) {
        if (!dom_valid_status(value)) {
            return "STATUS";
        }
        snprintf(finding->status, sizeof(finding->status), "%s", value);
        return NULL;
    }
    int valid = 0;
    long long number = lex_parse_int(value, &valid);
    if (strcmp(key, "severity") == 0) {
        if (!valid || number < 1 || number > 5) {
            return "SEVERITY";
        }
        finding->severity = number;
        return NULL;
    }
    if (!valid || number < 0 || number > 10000) {
        return "CONFIDENCE";
    }
    finding->confidence = number;
    return NULL;
}

void ops_init(Operations *ops) {
    memset(ops, 0, sizeof(*ops));
    reg_init(&ops->registry);
    jrn_init(&ops->journal);
}

void ops_free(Operations *ops) {
    reg_free(&ops->registry);
    jrn_free(&ops->journal);
}

OpResult ops_reg(Operations *ops, char tokens[][MAX_TOKEN], int count) {
    if (count != 6) {
        return op_fail("SYNTAX");
    }
    if (!lex_is_alnum(tokens[1], 12)) {
        return op_fail("ID");
    }
    if (!lex_is_alnum(tokens[2], 16)) {
        return op_fail("ASSET");
    }
    if (!dom_valid_category(tokens[3])) {
        return op_fail("CATEGORY");
    }
    int valid = 0;
    long long severity = lex_parse_int(tokens[4], &valid);
    if (!valid || severity < 1 || severity > 5) {
        return op_fail("SEVERITY");
    }
    long long confidence = lex_parse_int(tokens[5], &valid);
    if (!valid || confidence < 0 || confidence > 10000) {
        return op_fail("CONFIDENCE");
    }
    if (reg_get(&ops->registry, tokens[1]) != NULL) {
        return op_fail("DUP");
    }
    Finding finding = dom_build(tokens[1], tokens[2], tokens[3], severity,
                                confidence);
    jrn_record(&ops->journal, &ops->registry);
    reg_add(&ops->registry, finding);
    return op_ok("REGISTER", &finding, 0);
}

OpResult ops_update(Operations *ops, char tokens[][MAX_TOKEN], int count) {
    if (count < 3) {
        return op_fail("SYNTAX");
    }
    Finding *current = reg_get(&ops->registry, tokens[1]);
    if (current == NULL) {
        return op_fail("NOTFOUND");
    }
    char keys[16][MAX_TOKEN];
    char values[16][MAX_TOKEN];
    int change_count = 0;
    for (int i = 2; i < count; i++) {
        char key[MAX_TOKEN];
        char value[MAX_TOKEN];
        if (!lex_parse_assignment(tokens[i], key, value)) {
            return op_fail("ARG");
        }
        if (strcmp(key, "asset") != 0 && strcmp(key, "category") != 0 &&
            strcmp(key, "severity") != 0 && strcmp(key, "confidence") != 0 &&
            strcmp(key, "status") != 0) {
            return op_fail("FIELD");
        }
        bool replaced = false;
        for (int j = 0; j < change_count; j++) {
            if (strcmp(keys[j], key) == 0) {
                snprintf(values[j], MAX_TOKEN, "%s", value);
                replaced = true;
                break;
            }
        }
        if (!replaced && change_count < 16) {
            snprintf(keys[change_count], MAX_TOKEN, "%s", key);
            snprintf(values[change_count], MAX_TOKEN, "%s", value);
            change_count++;
        }
    }
    Finding updated = *current;
    for (int i = 0; i < change_count; i++) {
        const char *error = op_apply(&updated, keys[i], values[i]);
        if (error != NULL) {
            return op_fail(error);
        }
    }
    if (!dom_valid_transition(current->status, updated.status)) {
        return op_fail("TRANSITION");
    }
    updated.score = dom_score(updated.severity, updated.confidence);
    updated.alert = dom_alert(updated.severity, updated.confidence);
    jrn_record(&ops->journal, &ops->registry);
    reg_replace(&ops->registry, &updated, current->alert);
    return op_ok("UPDATE", &updated, 0);
}

OpResult ops_remove(Operations *ops, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        return op_fail("SYNTAX");
    }
    Finding *finding = reg_get(&ops->registry, tokens[1]);
    if (finding == NULL) {
        return op_fail("NOTFOUND");
    }
    if (strcmp(finding->status, "RESOLVED") != 0 &&
        strcmp(finding->status, "SUPPRESSED") != 0) {
        return op_fail("STATE");
    }
    Finding saved = *finding;
    jrn_record(&ops->journal, &ops->registry);
    reg_remove(&ops->registry, tokens[1]);
    return op_ok("REMOVE", &saved, 0);
}

OpResult ops_rollback(Operations *ops, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        return op_fail("SYNTAX");
    }
    int valid = 0;
    long long steps = lex_parse_int(tokens[1], &valid);
    if (!valid || steps < 0) {
        return op_fail("ARG");
    }
    if (steps > jrn_size(&ops->journal)) {
        return op_fail("RANGE");
    }
    jrn_rollback(&ops->journal, &ops->registry, steps);
    return op_ok("ROLLBACK", NULL, steps);
}
