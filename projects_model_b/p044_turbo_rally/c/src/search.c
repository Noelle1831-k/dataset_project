#include "common.h"

static Registry *sort_registry = NULL;
static int sort_mode = 0;

typedef struct {
    int64_t time_ms;
    char id[ID_SIZE];
} Entry;

static bool search_allows(const ParamList *params, const char *const *allowed, int count)
{
    for (int i = 0; i < params->count; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(params->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

static bool class_exact(const char *text)
{
    return strcmp(text, "buggy") == 0 || strcmp(text, "truck") == 0
        || strcmp(text, "rally") == 0;
}

static bool weather_exact(const char *text)
{
    return strcmp(text, "dry") == 0 || strcmp(text, "wet") == 0
        || strcmp(text, "mud") == 0 || strcmp(text, "snow") == 0;
}

static int attempt_cmp(const void *left_ptr, const void *right_ptr)
{
    const Attempt *left = left_ptr;
    const Attempt *right = right_ptr;
    int cmp = 0;
    if (sort_mode == 0) {
        int lrank = strcmp(left->status, "finished") == 0 ? 0 : 1;
        int rrank = strcmp(right->status, "finished") == 0 ? 0 : 1;
        if (lrank != rrank) return lrank - rrank;
        if (left->time_ms != right->time_ms) return left->time_ms < right->time_ms ? -1 : 1;
        cmp = strcmp(left->id, right->id);
        if (cmp != 0) return cmp;
        if (left->stage != right->stage) return left->stage < right->stage ? -1 : 1;
        cmp = strcmp(left->weather, right->weather);
        return cmp != 0 ? cmp : left->sequence - right->sequence;
    }
    if (sort_mode == 1) {
        cmp = strcmp(left->id, right->id);
        if (cmp != 0) return cmp;
        if (left->stage != right->stage) return left->stage < right->stage ? -1 : 1;
        cmp = strcmp(left->weather, right->weather);
        return cmp != 0 ? cmp : left->sequence - right->sequence;
    }
    if (sort_mode == 2) {
        if (left->stage != right->stage) return left->stage < right->stage ? -1 : 1;
        if (left->time_ms != right->time_ms) return left->time_ms < right->time_ms ? -1 : 1;
        cmp = strcmp(left->id, right->id);
        return cmp != 0 ? cmp : left->sequence - right->sequence;
    }
    const Vehicle *lc = reg_find(sort_registry, left->id);
    const Vehicle *rc = reg_find(sort_registry, right->id);
    cmp = strcmp(lc->klass, rc->klass);
    if (cmp != 0) return cmp;
    cmp = strcmp(left->id, right->id);
    if (cmp != 0) return cmp;
    if (left->stage != right->stage) return left->stage < right->stage ? -1 : 1;
    return left->sequence - right->sequence;
}

static int entry_cmp(const void *left_ptr, const void *right_ptr)
{
    const Entry *left = left_ptr;
    const Entry *right = right_ptr;
    if (left->time_ms != right->time_ms) return left->time_ms < right->time_ms ? -1 : 1;
    return strcmp(left->id, right->id);
}

StatusCode search_query(Registry *reg, const ParamList *params, OutBuf *out)
{
    static const char *const allowed[] = {"class", "status", "stage", "weather",
        "min_time", "max_time", "sort", "order", "limit"};
    if (!search_allows(params, allowed, 9)) return ST_BAD_KEY;
    const char *status = lex_get(params, "status");
    if (status != NULL && strcmp(status, "finished") != 0 && strcmp(status, "dnf") != 0) {
        return ST_BAD_STATUS;
    }
    const char *weather = lex_get(params, "weather");
    if (weather != NULL && !weather_exact(weather)) return ST_BAD_WEATHER;
    const char *sort_text = lex_get(params, "sort");
    if (sort_text == NULL) sort_text = "time";
    if (strcmp(sort_text, "time") == 0) sort_mode = 0;
    else if (strcmp(sort_text, "id") == 0) sort_mode = 1;
    else if (strcmp(sort_text, "stage") == 0) sort_mode = 2;
    else if (strcmp(sort_text, "class") == 0) sort_mode = 3;
    else return ST_BAD_SORT;
    const char *order = lex_get(params, "order");
    if (order == NULL) order = "asc";
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) return ST_BAD_ORDER;
    int64_t limit = 20;
    StatusCode code = lex_int(lex_get(params, "limit") == NULL ? "20"
                              : lex_get(params, "limit"), 1, 100, &limit);
    if (code != ST_OK) return code;
    bool have_range = lex_get(params, "min_time") != NULL || lex_get(params, "max_time") != NULL;
    int64_t min_time = 0;
    int64_t max_time = 999999;
    if (have_range) {
        code = lex_int(lex_get(params, "min_time") == NULL ? "0"
                      : lex_get(params, "min_time"), 0, 999999, &min_time);
        if (code != ST_OK) return code;
        code = lex_int(lex_get(params, "max_time") == NULL ? "999999"
                      : lex_get(params, "max_time"), 0, 999999, &max_time);
        if (code != ST_OK) return code;
        if (min_time > max_time) return ST_BAD_RANGE;
    }
    const char *klass = lex_get(params, "class");
    if (klass != NULL && !class_exact(klass)) return ST_BAD_CLASS;
    int stage_filter = -1;
    if (lex_get(params, "stage") != NULL) {
        int64_t value = 0;
        code = lex_int(lex_get(params, "stage"), 1, 12, &value);
        if (code != ST_OK) return code;
        stage_filter = (int)value;
    }
    Attempt *chosen = malloc((size_t)(reg->rcount > 0 ? reg->rcount : 1) * sizeof(Attempt));
    if (chosen == NULL) return ST_INTERNAL;
    int total = 0;
    for (int i = 0; i < reg->rcount; ++i) {
        Attempt row = reg->results[i];
        Vehicle *car = reg_find(reg, row.id);
        if (car == NULL) continue;
        if (klass != NULL && strcmp(car->klass, klass) != 0) continue;
        if (status != NULL && strcmp(row.status, status) != 0) continue;
        if (stage_filter >= 0 && row.stage != stage_filter) continue;
        if (weather != NULL && strcmp(row.weather, weather) != 0) continue;
        if (have_range && strcmp(row.status, "finished") != 0) continue;
        if (have_range && row.time_ms < min_time) continue;
        if (have_range && row.time_ms > max_time) continue;
        chosen[total++] = row;
    }
    sort_registry = reg;
    if (total > 1) qsort(chosen, (size_t)total, sizeof(Attempt), attempt_cmp);
    if (strcmp(order, "desc") == 0) {
        for (int i = 0; i < total / 2; ++i) {
            Attempt temp = chosen[i];
            chosen[i] = chosen[total - 1 - i];
            chosen[total - 1 - i] = temp;
        }
    }
    int shown = total < (int)limit ? total : (int)limit;
    out_add(out, "RESULT count=%d total=%d\n", shown, total);
    for (int i = 0; i < shown; ++i) {
        Vehicle *car = reg_find(reg, chosen[i].id);
        out_add(out, "ROW id=%s class=%s stage=%d weather=%s status=%s "
                "time_ms=%" PRId64 " wear=%" PRId64 "\n", chosen[i].id,
                car->klass, chosen[i].stage, chosen[i].weather,
                chosen[i].status, chosen[i].time_ms, chosen[i].wear);
    }
    free(chosen);
    return ST_OK;
}

StatusCode search_leaderboard(Registry *reg, const ParamList *params, OutBuf *out)
{
    static const char *const allowed[] = {"stage", "class", "weather", "limit"};
    if (!search_allows(params, allowed, 4)) return ST_BAD_KEY;
    if (lex_get(params, "stage") == NULL) return ST_SYNTAX;
    int64_t stage_value = 0;
    StatusCode code = lex_int(lex_get(params, "stage"), 1, 12, &stage_value);
    if (code != ST_OK) return code;
    int stage = (int)stage_value;
    int64_t limit = 10;
    code = lex_int(lex_get(params, "limit") == NULL ? "10"
                  : lex_get(params, "limit"), 1, 100, &limit);
    if (code != ST_OK) return code;
    const char *weather = lex_get(params, "weather");
    if (weather != NULL && !weather_exact(weather)) return ST_BAD_WEATHER;
    const char *klass = lex_get(params, "class");
    Entry *entries = malloc((size_t)(reg->count > 0 ? reg->count : 1) * sizeof(Entry));
    if (entries == NULL) return ST_INTERNAL;
    int count = 0;
    for (int v = 0; v < reg->count; ++v) {
        Vehicle *car = &reg->vehicles[v];
        if (klass != NULL && strcmp(car->klass, klass) != 0) continue;
        bool found = false;
        int64_t best = 0;
        for (int i = 0; i < reg->rcount; ++i) {
            const Attempt *row = &reg->results[i];
            if (strcmp(row->id, car->id) != 0 || row->stage != stage
                || strcmp(row->status, "finished") != 0) continue;
            if (weather != NULL && strcmp(row->weather, weather) != 0) continue;
            if (!found || row->time_ms < best) {
                best = row->time_ms;
                found = true;
            }
        }
        if (found) {
            entries[count].time_ms = best;
            snprintf(entries[count].id, sizeof(entries[count].id), "%s", car->id);
            count += 1;
        }
    }
    if (count > 1) qsort(entries, (size_t)count, sizeof(Entry), entry_cmp);
    int shown = count < (int)limit ? count : (int)limit;
    out_add(out, "LEADERBOARD stage=%d entries=%d\n", stage, count);
    for (int i = 0; i < shown; ++i) {
        out_add(out, "RANK rank=%d id=%s time_ms=%" PRId64 "\n",
                i + 1, entries[i].id, entries[i].time_ms);
    }
    free(entries);
    return ST_OK;
}
