#include "common.h"

static void err_set(char *err, const char *code) {
    strcpy(err, code);
}

static bool require_case(const Registry *reg, const char *id, TestCase *out, char *err) {
    if (reg_find(reg, id, out) != ST_OK) {
        err_set(err, "NOTFOUND");
        return false;
    }
    return true;
}

static TestCase *mutable_case(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool ops_create(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err) {
    if (argc != 4) {
        err_set(err, "SYNTAX");
        return false;
    }
    TestCase item;
    if (!dom_build_case(args[0], args[1], args[2], args[3], &item, err)) {
        return false;
    }
    TestCase existing;
    if (reg_find(reg, item.id, &existing) == ST_OK) {
        err_set(err, "DUP");
        return false;
    }
    jrn_push(log, reg);
    if (!reg_add(reg, &item)) {
        err_set(err, "DUP");
        return false;
    }
    printf("OK CREATE %s %s p=%d dur=%" PRId64 "\n",
           item.id, item.suite, item.priority, item.duration_ms);
    return true;
}

bool ops_update(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err) {
    if (argc != 3) {
        err_set(err, "SYNTAX");
        return false;
    }
    TestCase item;
    if (!require_case(reg, args[0], &item, err)) {
        return false;
    }
    CaseStatus status = STAT_PENDING;
    if (!dom_status_from_token(args[1], &status)) {
        err_set(err, "ARG");
        return false;
    }
    int64_t duration = 0;
    LexCode code = lex_decode_int(args[2], 0, 60000, &duration);
    if (code != LEX_OK) {
        err_set(err, lex_code_name(code));
        return false;
    }
    jrn_push(log, reg);
    TestCase *stored = mutable_case(reg, item.id);
    stored->status = status;
    stored->duration_ms = duration;
    stored->attempts += 1;
    printf("OK UPDATE %s %s dur=%" PRId64 " attempts=%d\n",
           stored->id, kStatusNames[stored->status], stored->duration_ms, stored->attempts);
    return true;
}

bool ops_remove(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err) {
    if (argc != 1) {
        err_set(err, "SYNTAX");
        return false;
    }
    TestCase item;
    if (!require_case(reg, args[0], &item, err)) {
        return false;
    }
    jrn_push(log, reg);
    TestCase dropped;
    reg_remove(reg, item.id, &dropped);
    printf("OK REMOVE %s total=%d\n", item.id, reg_total(reg));
    return true;
}

bool ops_rollback(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err) {
    if (argc != 1) {
        err_set(err, "SYNTAX");
        return false;
    }
    int64_t steps = 0;
    LexCode code = lex_decode_int(args[0], 1, 64, &steps);
    if (code != LEX_OK) {
        err_set(err, lex_code_name(code));
        return false;
    }
    if (jrn_empty(log)) {
        err_set(err, "EMPTY");
        return false;
    }
    if (steps > (int64_t)jrn_length(log)) {
        err_set(err, "RANGE");
        return false;
    }
    Snapshot target = jrn_rewind(log, (int)steps);
    reg_restore(reg, target.cases, target.count);
    free(target.cases);
    printf("OK ROLLBACK %" PRId64 " total=%d\n", steps, reg_total(reg));
    return true;
}
