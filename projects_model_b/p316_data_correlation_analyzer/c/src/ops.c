#include "common.h"

StatusCode ops_take_id(const KvList *kv, char *oid, KvList *fields, CliErr *err)
{
    int id_index = lex_kv_find(kv, "id");
    int index = 0;

    if (id_index < 0) {
        return err_set(err, "ARG");
    }
    if (lex_parse_id(kv->vals[id_index], oid, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    fields->count = 0;
    fields->overflow = kv->overflow;
    for (index = 0; index < kv->count; index += 1) {
        if (index == id_index) {
            continue;
        }
        memcpy(fields->keys[fields->count], kv->keys[index],
               strlen(kv->keys[index]) + 1);
        memcpy(fields->vals[fields->count], kv->vals[index],
               strlen(kv->vals[index]) + 1);
        fields->count += 1;
    }
    return ST_OK;
}

StatusCode ops_register(Registry *reg, Journal *journal, const KvList *kv,
                        LineBuf *out, CliErr *err)
{
    char oid[ID_LEN];
    KvList fields;
    Obs obs;
    Registry *before = NULL;

    if (ops_take_id(kv, oid, &fields, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (dom_build_obs(oid, &fields, &obs, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    before = reg_snapshot(reg);
    if (reg_add(reg, &obs, err) != ST_OK) {
        free(before);
        return ST_BAD_ARG;
    }
    if (before != NULL) {
        jrn_push(journal, before);
    }
    lb_addf(out, "OK REGISTER id=%s fields=%d total=%d", oid, obs.count,
            reg_count(reg));
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const KvList *kv,
                      LineBuf *out, CliErr *err)
{
    char oid[ID_LEN];
    KvList fields;
    Field patch[MAX_VARS];
    int patch_count = 0;
    int changed = 0;
    int spot = 0;
    Registry *before = NULL;

    if (ops_take_id(kv, oid, &fields, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, oid) < 0) {
        return err_set(err, "NO_ID");
    }
    if (dom_validate_patch(&fields, patch, &patch_count, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    before = reg_snapshot(reg);
    if (reg_patch(reg, oid, patch, patch_count, &changed, err) != ST_OK) {
        free(before);
        return ST_BAD_ARG;
    }
    if (before != NULL) {
        jrn_push(journal, before);
    }
    spot = reg_find(reg, oid);
    lb_addf(out, "OK UPDATE id=%s fields=%d changed=%d total=%d", oid,
            reg->rows[spot].count, changed, reg_count(reg));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const KvList *kv,
                      LineBuf *out, CliErr *err)
{
    char oid[ID_LEN];
    Registry *before = NULL;

    if (kv->count != 1 || lex_kv_find(kv, "id") < 0) {
        return err_set(err, "ARG");
    }
    if (lex_parse_id(kv->vals[0], oid, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, oid) < 0) {
        return err_set(err, "NO_ID");
    }
    before = reg_snapshot(reg);
    if (reg_remove(reg, oid, err) != ST_OK) {
        free(before);
        return ST_BAD_ARG;
    }
    if (before != NULL) {
        jrn_push(journal, before);
    }
    lb_addf(out, "OK REMOVE id=%s total=%d", oid, reg_count(reg));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const KvList *kv,
                        LineBuf *out, CliErr *err)
{
    int64_t window = 1;
    int restored = 0;
    int index = 0;
    int slot = 0;
    Registry *snap = NULL;

    for (index = 0; index < kv->count; index += 1) {
        if (strcmp(kv->keys[index], "n") != 0) {
            return err_set(err, "ARG");
        }
    }
    if (jrn_depth(journal) == 0) {
        return err_set(err, "NO_HISTORY");
    }
    slot = lex_kv_find(kv, "n");
    if (slot >= 0) {
        if (lex_parse_bounded(kv->vals[slot], 1, JOURNAL_LIMIT, "ARG", &window,
                              err) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    snap = jrn_pop(journal, window, &restored);
    if (snap != NULL) {
        reg_restore(reg, snap);
        free(snap);
    }
    lb_addf(out, "OK ROLLBACK restored=%d depth=%d", restored, jrn_depth(journal));
    return ST_OK;
}
