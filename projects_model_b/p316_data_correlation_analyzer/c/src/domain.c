#include "common.h"

static void dom_insert_field(Field *fields, int *count, const char *name,
                             int64_t value)
{
    int spot = 0;
    int index = 0;

    while (spot < *count && strcmp(fields[spot].name, name) < 0) {
        spot += 1;
    }
    for (index = *count; index > spot; index -= 1) {
        fields[index] = fields[index - 1];
    }
    memcpy(fields[spot].name, name, strlen(name) + 1);
    fields[spot].value = value;
    *count += 1;
}

StatusCode dom_build_obs(const char *oid, const KvList *kv, Obs *out,
                         CliErr *err)
{
    int index = 0;
    int count = 0;
    char name[NAME_LEN];
    int64_t value = 0;

    memset(out, 0, sizeof(Obs));
    if (lex_parse_id(oid, out->id, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (kv->count == 0) {
        return err_set(err, "EMPTY");
    }
    if (kv->overflow || kv->count > MAX_VARS) {
        return err_set(err, "CAP");
    }
    for (index = 0; index < kv->count; index += 1) {
        if (lex_parse_var(kv->keys[index], name, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_parse_bounded(kv->vals[index], INT_MIN_VALUE, INT_MAX_VALUE,
                              "RANGE", &value, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        dom_insert_field(out->fields, &count, name, value);
    }
    out->count = count;
    return ST_OK;
}

StatusCode dom_validate_patch(const KvList *kv, Field *fields, int *count,
                              CliErr *err)
{
    int index = 0;
    char name[NAME_LEN];
    int64_t value = 0;

    *count = 0;
    if (kv->count == 0) {
        return err_set(err, "EMPTY");
    }
    if (kv->overflow || kv->count > MAX_VARS) {
        return err_set(err, "CAP");
    }
    for (index = 0; index < kv->count; index += 1) {
        if (lex_parse_var(kv->keys[index], name, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_parse_bounded(kv->vals[index], INT_MIN_VALUE, INT_MAX_VALUE,
                              "RANGE", &value, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        dom_insert_field(fields, count, name, value);
    }
    return ST_OK;
}

int64_t dom_magnitude(int64_t r_bp)
{
    return r_bp >= 0 ? r_bp : -r_bp;
}

const char *dom_direction(int64_t r_bp)
{
    if (r_bp > 0) {
        return "POS";
    }
    if (r_bp < 0) {
        return "NEG";
    }
    return "ZERO";
}

const char *dom_classify(int64_t r_bp)
{
    int64_t mag = dom_magnitude(r_bp);

    if (mag >= STRONG_BP) {
        return "STRONG";
    }
    if (mag >= MODERATE_BP) {
        return "MODERATE";
    }
    if (mag >= WEAK_BP) {
        return "WEAK";
    }
    return "NONE";
}
