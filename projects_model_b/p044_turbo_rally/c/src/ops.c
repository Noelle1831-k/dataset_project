#include "common.h"

static bool ops_allows(const ParamList *params, const char *const *allowed, int count)
{
    for (int i = 0; i < params->count; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(params->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

static StatusCode ops_int_or(const ParamList *params, const char *key,
                             const char *fallback, int64_t low, int64_t high,
                             int64_t *out)
{
    const char *raw = lex_get(params, key);
    return lex_int(raw == NULL ? fallback : raw, low, high, out);
}

StatusCode ops_register(Registry *reg, Journal *journal, const ParamList *params,
                        OutBuf *out)
{
    static const char *const allowed[] = {"id", "name", "class", "grip",
                                          "power", "mass", "durability"};
    if (!ops_allows(params, allowed, 7)) {
        return ST_BAD_KEY;
    }
    const char *raw_id = lex_get(params, "id");
    if (raw_id == NULL) {
        return ST_MISSING_ID;
    }
    Vehicle car;
    memset(&car, 0, sizeof(car));
    StatusCode code = lex_id(raw_id, car.id, sizeof(car.id));
    if (code != ST_OK) {
        return code;
    }
    if (reg_find(reg, car.id) != NULL) {
        return ST_DUP_ID;
    }
    const char *raw_name = lex_get(params, "name");
    code = lex_name(raw_name == NULL ? car.id : raw_name, car.name, sizeof(car.name));
    if (code != ST_OK) {
        return code;
    }
    const char *raw_class = lex_get(params, "class");
    code = dom_class(raw_class == NULL ? "rally" : raw_class, car.klass, sizeof(car.klass));
    if (code != ST_OK) {
        return code;
    }
    code = ops_int_or(params, "grip", "60", 0, 100, &car.grip);
    if (code != ST_OK) return code;
    code = ops_int_or(params, "power", "65", 0, 100, &car.power);
    if (code != ST_OK) return code;
    code = ops_int_or(params, "mass", "45", 10, 100, &car.mass);
    if (code != ST_OK) return code;
    code = ops_int_or(params, "durability", "70", 1, 100, &car.durability);
    if (code != ST_OK) return code;
    code = jrn_capture(journal, "REGISTER");
    if (code != ST_OK) return code;
    code = reg_add(reg, &car);
    if (code != ST_OK) return code;
    out_add(out, "OK REGISTER id=%s class=%s\n", car.id, car.klass);
    return ST_OK;
}

StatusCode ops_tune(Registry *reg, Journal *journal, const ParamList *params,
                    OutBuf *out)
{
    static const char *const allowed[] = {"id", "grip", "power", "mass", "durability"};
    if (!ops_allows(params, allowed, 5)) {
        return ST_BAD_KEY;
    }
    const char *raw_id = lex_get(params, "id");
    if (raw_id == NULL) return ST_MISSING_ID;
    char id[ID_SIZE];
    StatusCode code = lex_id(raw_id, id, sizeof(id));
    if (code != ST_OK) return code;
    Vehicle *car = reg_find(reg, id);
    if (car == NULL) return ST_UNKNOWN_ID;
    const char *names[] = {"grip", "power", "mass", "durability"};
    int64_t deltas[4] = {0, 0, 0, 0};
    bool changed = false;
    for (int i = 0; i < 4; ++i) {
        const char *raw = lex_get(params, names[i]);
        if (raw != NULL) {
            code = lex_int(raw, -100, 100, &deltas[i]);
            if (code != ST_OK) return code;
            changed = true;
        }
    }
    if (!changed) return ST_SYNTAX;
    int64_t proposed[4] = {car->grip + deltas[0], car->power + deltas[1],
                           car->mass + deltas[2], car->durability + deltas[3]};
    const int64_t lows[4] = {0, 0, 10, 1};
    const int64_t highs[4] = {100, 100, 100, 100};
    for (int i = 0; i < 4; ++i) {
        if (proposed[i] < lows[i] || proposed[i] > highs[i]) return ST_BAD_VALUE;
    }
    code = jrn_capture(journal, "TUNE");
    if (code != ST_OK) return code;
    car->grip = proposed[0];
    car->power = proposed[1];
    car->mass = proposed[2];
    car->durability = proposed[3];
    car->tunes += 1;
    out_add(out, "OK TUNE id=%s grip=%" PRId64 " power=%" PRId64
            " mass=%" PRId64 " durability=%" PRId64 " tunes=%" PRId64 "\n",
            car->id, car->grip, car->power, car->mass, car->durability, car->tunes);
    return ST_OK;
}

StatusCode ops_run(Registry *reg, Journal *journal, const ParamList *params,
                   OutBuf *out)
{
    static const char *const allowed[] = {"id", "stage", "weather", "surface"};
    if (!ops_allows(params, allowed, 4)) return ST_BAD_KEY;
    const char *raw_id = lex_get(params, "id");
    if (raw_id == NULL) return ST_MISSING_ID;
    char id[ID_SIZE];
    StatusCode code = lex_id(raw_id, id, sizeof(id));
    if (code != ST_OK) return code;
    Vehicle *car = reg_find(reg, id);
    if (car == NULL) return ST_UNKNOWN_ID;
    const char *raw_stage = lex_get(params, "stage");
    const char *raw_weather = lex_get(params, "weather");
    const char *raw_surface = lex_get(params, "surface");
    if (raw_stage == NULL || raw_weather == NULL || raw_surface == NULL) return ST_SYNTAX;
    int64_t stage_value = 0;
    int64_t surface = 0;
    code = lex_int(raw_stage, 1, 12, &stage_value);
    if (code != ST_OK) return code;
    code = lex_int(raw_surface, 1, 5, &surface);
    if (code != ST_OK) return code;
    if (dom_weather(raw_weather) < 0) return ST_BAD_WEATHER;
    Attempt attempt;
    code = dom_simulate(car, (int)stage_value, raw_weather, surface, &attempt);
    if (code != ST_OK) return code;
    code = jrn_capture(journal, "RUN");
    if (code != ST_OK) return code;
    code = reg_append(reg, &attempt);
    if (code != ST_OK) return code;
    out_add(out, "OK RUN id=%s stage=%d weather=%s status=%s time_ms=%" PRId64
            " wear=%" PRId64 "\n", attempt.id, attempt.stage, attempt.weather,
            attempt.status, attempt.time_ms, attempt.wear);
    return ST_OK;
}

StatusCode ops_rollback(Journal *journal, const ParamList *params, OutBuf *out)
{
    if (params->count != 1 || strcmp(params->items[0].key, "n") != 0) return ST_BAD_KEY;
    int64_t steps = 0;
    StatusCode code = lex_int(params->items[0].value, 1, 256, &steps);
    if (code != ST_OK) return code;
    int remaining = jrn_rollback(journal, (int)steps);
    if (remaining < 0) return ST_EMPTY;
    out_add(out, "OK ROLLBACK depth=%d\n", remaining);
    return ST_OK;
}
