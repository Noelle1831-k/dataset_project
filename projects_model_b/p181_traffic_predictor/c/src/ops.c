#include "common.h"

static OpResult fail_result(const char *code)
{
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = false;
    result.code = code;
    return result;
}

void ops_init(OperationEngine *engine)
{
    memset(engine, 0, sizeof(*engine));
}

static bool take_snapshot(OperationEngine *engine)
{
    return jrn_record_registry(&engine->journal, &engine->registry,
                               engine->alerts);
}

OpResult ops_register(OperationEngine *engine, char *args[], int argc)
{
    if (argc != 6) {
        return fail_result("BAD_ARITY");
    }
    if (!lex_is_token(args[0]) || !lex_is_token(args[1])) {
        return fail_result("BAD_ID");
    }
    const int64_t lows[4] = {100, 5, 100, 0};
    const int64_t highs[4] = {100000, 120, 10000, 50000};
    int64_t nums[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        IntResult parsed = lex_parse_bounded(args[i + 2], lows[i], highs[i]);
        if (!parsed.ok) {
            return fail_result(parsed.error);
        }
        nums[i] = parsed.value;
    }
    if (reg_lookup(&engine->registry, args[0]) != NULL) {
        return fail_result("DUPLICATE_ID");
    }
    if (!take_snapshot(engine)) {
        return fail_result("CAPACITY");
    }
    Segment segment = dom_make_segment(args[0], args[1], nums[0], nums[1],
                                       nums[2], nums[3]);
    reg_add(&engine->registry, &segment);
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    result.kind = "register";
    snprintf(result.id, sizeof(result.id), "%s", args[0]);
    snprintf(result.corridor, sizeof(result.corridor), "%s", args[1]);
    return result;
}

OpResult ops_update(OperationEngine *engine, char *args[], int argc)
{
    if (argc != 3) {
        return fail_result("BAD_ARITY");
    }
    Segment *segment = reg_lookup(&engine->registry, args[0]);
    if (segment == NULL) {
        return fail_result("NOT_FOUND");
    }
    const char *field = lex_parse_field(args[1]);
    if (field == NULL) {
        return fail_result("BAD_FIELD");
    }
    char value_text[16];
    int64_t numeric_value = 0;
    bool status_field = strcmp(field, "status") == 0;
    if (status_field) {
        const char *status = lex_parse_status(args[2]);
        if (status == NULL) {
            return fail_result("BAD_STATUS");
        }
        snprintf(value_text, sizeof(value_text), "%s", status);
    } else {
        int64_t low = 5;
        int64_t high = 120;
        if (strcmp(field, "volume") == 0) {
            low = 0;
            high = 50000;
        } else if (strcmp(field, "capacity") == 0) {
            low = 100;
            high = 10000;
        }
        IntResult parsed = lex_parse_bounded(args[2], low, high);
        if (!parsed.ok) {
            return fail_result(parsed.error);
        }
        numeric_value = parsed.value;
        snprintf(value_text, sizeof(value_text), "%" PRId64, numeric_value);
    }
    if (!take_snapshot(engine)) {
        return fail_result("CAPACITY");
    }
    if (status_field) {
        segment->closed = strcmp(value_text, "CLOSED") == 0;
    } else if (strcmp(field, "volume") == 0) {
        segment->volume_vph = numeric_value;
    } else if (strcmp(field, "capacity") == 0) {
        segment->capacity_vph = numeric_value;
    } else {
        segment->freeflow_kph = numeric_value;
    }
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    result.kind = "update";
    snprintf(result.id, sizeof(result.id), "%s", args[0]);
    snprintf(result.field, sizeof(result.field), "%s", field);
    snprintf(result.value_text, sizeof(result.value_text), "%s", value_text);
    return result;
}

OpResult ops_forecast(OperationEngine *engine, const char *id, int64_t hour)
{
    Segment *segment = reg_lookup(&engine->registry, id);
    if (segment == NULL) {
        return fail_result("NOT_FOUND");
    }
    if (segment->closed) {
        return fail_result("SEGMENT_CLOSED");
    }
    Forecast forecast = dom_predict(segment, hour);
    if (forecast.alert != 0) {
        if (!take_snapshot(engine)) {
            return fail_result("CAPACITY");
        }
        engine->alerts++;
    }
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    result.kind = "predict";
    result.segment = *segment;
    result.forecast = forecast;
    return result;
}

OpResult ops_rollback(OperationEngine *engine, int64_t steps)
{
    Snapshot *target = NULL;
    int64_t restored = jrn_rollback(&engine->journal, steps, &target);
    if (steps > 0 && restored == 0) {
        return fail_result("NO_HISTORY");
    }
    if (restored > 0 && target != NULL) {
        reg_restore(&engine->registry, target->segments, target->count);
        engine->alerts = target->alerts;
        free(target->segments);
        free(target);
    }
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.ok = true;
    result.kind = "rollback";
    result.requested = steps;
    result.restored = restored;
    return result;
}
