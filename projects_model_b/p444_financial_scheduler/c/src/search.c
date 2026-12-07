#include "common.h"

static bool key_known(const Pairs *pairs, const char *const *allowed, int count)
{
    int index;
    for (index = 0; index < pairs->count; index += 1) {
        int probe;
        bool found = false;
        for (probe = 0; probe < count; probe += 1) {
            if (strcmp(pairs->items[index].key, allowed[probe]) == 0) {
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

static StatusCode read_enum(const Pairs *pairs, const char *key,
                            const char *const *allowed, int count,
                            char *target, size_t capacity)
{
    const char *value;
    int index;
    if (!pairs_has(pairs, key)) {
        return ST_OK;
    }
    value = pairs_get(pairs, key);
    for (index = 0; index < count; index += 1) {
        if (strcmp(value, allowed[index]) == 0) {
            snprintf(target, capacity, "%s", value);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode srch_parse_filter(const Pairs *pairs, FilterConfig *config)
{
    static const char *const keys[] = {"kind", "cycle", "status", "min", "max",
                                       "sort", "order", "limit"};
    static const char *const kinds[] = {"any", "income", "expense"};
    static const char *const cycles[] = {"any", "monthly", "once"};
    static const char *const statuses[] = {"any", "active", "suspended"};
    static const char *const sorts[] = {"id", "amount", "day", "name"};
    static const char *const orders[] = {"asc", "desc"};
    StatusCode code;
    if (!key_known(pairs, keys, 8)) {
        return ST_SYNTAX;
    }
    snprintf(config->kind, sizeof(config->kind), "any");
    snprintf(config->cycle, sizeof(config->cycle), "any");
    snprintf(config->status, sizeof(config->status), "any");
    config->min_amount = 0;
    config->max_amount = INT64_MAX;
    snprintf(config->sort_key, sizeof(config->sort_key), "id");
    snprintf(config->order, sizeof(config->order), "asc");
    config->limit = 0;
    code = read_enum(pairs, "kind", kinds, 3, config->kind, sizeof(config->kind));
    if (code != ST_OK) {
        return code;
    }
    code = read_enum(pairs, "cycle", cycles, 3, config->cycle, sizeof(config->cycle));
    if (code != ST_OK) {
        return code;
    }
    code = read_enum(pairs, "status", statuses, 3, config->status, sizeof(config->status));
    if (code != ST_OK) {
        return code;
    }
    code = read_enum(pairs, "sort", sorts, 4, config->sort_key, sizeof(config->sort_key));
    if (code != ST_OK) {
        return code;
    }
    code = read_enum(pairs, "order", orders, 2, config->order, sizeof(config->order));
    if (code != ST_OK) {
        return code;
    }
    {
        static const char *const numeric[] = {"min", "max", "limit"};
        int index;
        for (index = 0; index < 3; index += 1) {
            int64_t value = 0;
            if (!pairs_has(pairs, numeric[index])) {
                continue;
            }
            code = lex_decode_int(pairs_get(pairs, numeric[index]), &value);
            if (code != ST_OK) {
                return code;
            }
            if (strcmp(numeric[index], "min") == 0) {
                config->min_amount = value;
            } else if (strcmp(numeric[index], "max") == 0) {
                config->max_amount = value;
            } else {
                config->limit = value;
            }
        }
    }
    if (config->limit < 0 || config->limit > SRCH_MAX_LIMIT) {
        return ST_RANGE;
    }
    return ST_OK;
}

bool srch_matches(const Entry *entry, const FilterConfig *config)
{
    if (strcmp(config->kind, "any") != 0 && strcmp(entry->kind, config->kind) != 0) {
        return false;
    }
    if (strcmp(config->cycle, "any") != 0 && strcmp(entry->cycle, config->cycle) != 0) {
        return false;
    }
    if (strcmp(config->status, "any") != 0 && strcmp(entry->status, config->status) != 0) {
        return false;
    }
    return config->min_amount <= entry->amount && entry->amount <= config->max_amount;
}

static int compare_primary(const Entry *left, const Entry *right,
                           const FilterConfig *config)
{
    if (strcmp(config->sort_key, "amount") == 0) {
        if (left->amount < right->amount) {
            return -1;
        }
        if (left->amount > right->amount) {
            return 1;
        }
        return 0;
    }
    if (strcmp(config->sort_key, "day") == 0) {
        if (left->day < right->day) {
            return -1;
        }
        if (left->day > right->day) {
            return 1;
        }
        return 0;
    }
    if (strcmp(config->sort_key, "name") == 0) {
        return strcmp(left->name, right->name);
    }
    return strcmp(left->id, right->id);
}

static bool entry_before(const Entry *left, const Entry *right,
                         const FilterConfig *config)
{
    int primary = compare_primary(left, right, config);
    if (primary != 0) {
        return strcmp(config->order, "desc") == 0 ? primary > 0 : primary < 0;
    }
    if (left->day != right->day) {
        return left->day < right->day;
    }
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_apply_filter(const Registry *registry, const Pairs *pairs, LineBuf *out)
{
    FilterConfig config;
    Entry found[REG_MAX_ENTRIES];
    int count = 0;
    int index;
    int shown;
    StatusCode code = srch_parse_filter(pairs, &config);
    if (code != ST_OK) {
        return code;
    }
    for (index = 0; index < registry->count; index += 1) {
        if (srch_matches(&registry->items[index], &config)) {
            found[count] = registry->items[index];
            count += 1;
        }
    }
    for (index = 1; index < count; index += 1) {
        Entry key = found[index];
        int slot = index - 1;
        while (slot >= 0 && entry_before(&key, &found[slot], &config)) {
            found[slot + 1] = found[slot];
            slot -= 1;
        }
        found[slot + 1] = key;
    }
    shown = count;
    if (config.limit > 0 && config.limit < (int64_t)shown) {
        shown = (int)config.limit;
    }
    out_add(out, "COUNT %d", count);
    out_add(out, "ROWS %d", shown);
    for (index = 0; index < shown; index += 1) {
        char row[OUT_LINE_MAX];
        dom_render_entry(&found[index], row, sizeof(row));
        out_add(out, "%s", row);
    }
    return ST_OK;
}

static bool leader_before(const Entry *left, const Entry *right)
{
    if (left->amount != right->amount) {
        return left->amount > right->amount;
    }
    if (left->day != right->day) {
        return left->day < right->day;
    }
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_leaderboard(const Registry *registry, const Pairs *pairs, LineBuf *out)
{
    static const char *const keys[] = {"k", "kind"};
    static const char *const kinds[] = {"income", "expense"};
    const char *raw;
    char kind[DOM_KIND_MAX];
    Entry found[REG_MAX_ENTRIES];
    int count = 0;
    int shown;
    int index;
    int64_t top = 0;
    StatusCode code;
    if (!key_known(pairs, keys, 2)) {
        return ST_SYNTAX;
    }
    if (!pairs_has(pairs, "k")) {
        return ST_BAD_ARG;
    }
    code = lex_decode_int(pairs_get(pairs, "k"), &top);
    if (code != ST_OK) {
        return code;
    }
    if (top < 1 || top > SRCH_MAX_TOP) {
        return ST_RANGE;
    }
    snprintf(kind, sizeof(kind), "expense");
    raw = pairs_get(pairs, "kind");
    if (raw != NULL) {
        int probe;
        bool found_kind = false;
        for (probe = 0; probe < 2; probe += 1) {
            if (strcmp(raw, kinds[probe]) == 0) {
                found_kind = true;
                break;
            }
        }
        if (!found_kind) {
            return ST_BAD_ARG;
        }
        snprintf(kind, sizeof(kind), "%s", raw);
    }
    if (reg_count(registry) == 0) {
        return ST_EMPTY;
    }
    for (index = 0; index < registry->count; index += 1) {
        const Entry *entry = &registry->items[index];
        if (strcmp(entry->status, "active") == 0 && strcmp(entry->kind, kind) == 0) {
            found[count] = *entry;
            count += 1;
        }
    }
    for (index = 1; index < count; index += 1) {
        Entry key = found[index];
        int slot = index - 1;
        while (slot >= 0 && leader_before(&key, &found[slot])) {
            found[slot + 1] = found[slot];
            slot -= 1;
        }
        found[slot + 1] = key;
    }
    shown = count;
    if (top < (int64_t)shown) {
        shown = (int)top;
    }
    out_add(out, "TOP %d", shown);
    for (index = 0; index < shown; index += 1) {
        out_add(out, "RANK %d id=%s amount=%" PRId64 " day=%d", index + 1,
                found[index].id, found[index].amount, found[index].day);
    }
    return ST_OK;
}
