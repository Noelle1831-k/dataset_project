#include "common.h"

const char *ops_add(OperationEngine *engine, char **args, int nargs,
                    char *out, size_t out_cap)
{
    Stroke stroke;
    const char *error = NULL;
    long long size = 0;
    long long opacity = 0;
    int brush_index;
    int blend_index;

    if (nargs != 5) {
        return PP_ERR_SYNTAX;
    }
    if (!lex_is_identifier(args[0])) {
        return PP_ERR_VALUE;
    }
    brush_index = lex_decode_choice(args[1], PP_BRUSHES, PP_BRUSH_COUNT);
    if (brush_index < 0) {
        return PP_ERR_VALUE;
    }
    if (!lex_decode_bounded(args[2], 1, PP_MAX_SIZE, &size)) {
        return PP_ERR_VALUE;
    }
    if (!lex_decode_bounded(args[3], 0, PP_MAX_OPACITY, &opacity)) {
        return PP_ERR_VALUE;
    }
    blend_index = lex_decode_choice(args[4], PP_BLENDS, PP_BLEND_COUNT);
    if (blend_index < 0) {
        return PP_ERR_VALUE;
    }
    if (reg_contains(engine->registry, args[0])) {
        return PP_ERR_DUPLICATE;
    }
    error = dom_build_stroke(&stroke, args[0], PP_BRUSHES[brush_index],
                             (int)size, (int)opacity, PP_BLENDS[blend_index]);
    if (error != NULL) {
        return error;
    }
    jrn_capture(engine->journal, engine->registry);
    reg_add(engine->registry, &stroke);
    snprintf(out, out_cap, "OK ADD id=%s total=%d", stroke.id,
             reg_count(engine->registry));
    return NULL;
}

const char *ops_update(OperationEngine *engine, char **args, int nargs,
                       char *out, size_t out_cap)
{
    Stroke *current = NULL;
    int pending_size = 0;
    int pending_opacity = 0;
    char pending_blend[PP_NAME_CAP] = {0};
    int changed = 0;
    int seen_size = 0;
    int seen_opacity = 0;
    int seen_blend = 0;
    int index;

    if (nargs < 2 || nargs > 4) {
        return PP_ERR_SYNTAX;
    }
    current = reg_get(engine->registry, args[0]);
    if (current == NULL) {
        return PP_ERR_NOT_FOUND;
    }
    pending_size = current->size;
    pending_opacity = current->opacity;
    snprintf(pending_blend, sizeof(pending_blend), "%s", current->blend);
    for (index = 1; index < nargs; index++) {
        char *key = NULL;
        char *raw = NULL;
        long long value = 0;

        if (!lex_split_key_value(args[index], &key, &raw)) {
            return PP_ERR_SYNTAX;
        }
        if (strcmp(key, "size") == 0) {
            if (seen_size) {
                return PP_ERR_KEY;
            }
            if (!lex_decode_bounded(raw, 1, PP_MAX_SIZE, &value)) {
                return PP_ERR_VALUE;
            }
            pending_size = (int)value;
            seen_size = 1;
            changed++;
        } else if (strcmp(key, "opacity") == 0) {
            if (seen_opacity) {
                return PP_ERR_KEY;
            }
            if (!lex_decode_bounded(raw, 0, PP_MAX_OPACITY, &value)) {
                return PP_ERR_VALUE;
            }
            pending_opacity = (int)value;
            seen_opacity = 1;
            changed++;
        } else if (strcmp(key, "blend") == 0) {
            int blend_index;
            if (seen_blend) {
                return PP_ERR_KEY;
            }
            blend_index = lex_decode_choice(raw, PP_BLENDS, PP_BLEND_COUNT);
            if (blend_index < 0) {
                return PP_ERR_VALUE;
            }
            snprintf(pending_blend, sizeof(pending_blend), "%s", PP_BLENDS[blend_index]);
            seen_blend = 1;
            changed++;
        } else {
            return PP_ERR_KEY;
        }
    }
    jrn_capture(engine->journal, engine->registry);
    current->size = pending_size;
    current->opacity = pending_opacity;
    if (seen_blend) {
        snprintf(current->blend, sizeof(current->blend), "%s", pending_blend);
    }
    snprintf(out, out_cap, "OK UPDATE id=%s changed=%d", args[0], changed);
    return NULL;
}

const char *ops_remove(OperationEngine *engine, char **args, int nargs,
                       char *out, size_t out_cap)
{
    if (nargs != 1) {
        return PP_ERR_SYNTAX;
    }
    if (!reg_contains(engine->registry, args[0])) {
        return PP_ERR_NOT_FOUND;
    }
    jrn_capture(engine->journal, engine->registry);
    reg_remove(engine->registry, args[0]);
    snprintf(out, out_cap, "OK REMOVE id=%s total=%d", args[0],
             reg_count(engine->registry));
    return NULL;
}

const char *ops_rollback(OperationEngine *engine, char **args, int nargs,
                         char *out, size_t out_cap)
{
    long long steps = 0;
    long long effective;

    if (nargs != 1) {
        return PP_ERR_SYNTAX;
    }
    if (!lex_decode_int(args[0], &steps)) {
        return PP_ERR_VALUE;
    }
    if (steps > PP_MAX_ROLLBACK) {
        return PP_ERR_VALUE;
    }
    effective = jrn_rollback(engine->journal, engine->registry, steps);
    snprintf(out, out_cap, "OK ROLLBACK steps=%lld total=%d", effective,
             reg_count(engine->registry));
    return NULL;
}

void ops_alert_counts(OperationEngine *engine, int *low, int *high,
                      int *oversize)
{
    int index;

    *low = 0;
    *high = 0;
    *oversize = 0;
    for (index = 0; index < engine->registry->count; index++) {
        Stroke *row = &engine->registry->rows[index];
        if (dom_is_low(row->opacity)) {
            (*low)++;
        }
        if (dom_is_high(row->opacity)) {
            (*high)++;
        }
        if (dom_is_oversize(row->size)) {
            (*oversize)++;
        }
    }
}
