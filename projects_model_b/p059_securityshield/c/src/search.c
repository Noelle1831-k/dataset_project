#include "common.h"

static bool member(const char *token, const char *const *values, size_t count) {
    for (size_t index = 0; index < count; index++) {
        if (strcmp(token, values[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool matches(const Device *device, const FilterSpec *spec) {
    if (spec->has_kind && strcmp(device->kind, spec->kind) != 0) return false;
    if (spec->has_status && strcmp(device->status, spec->status) != 0) return false;
    return device->score >= spec->min_score && device->score <= spec->max_score;
}

static bool before(const Device *left, const Device *right, const FilterSpec *spec) {
    if (strcmp(spec->sort_key, "id") == 0) {
        const int order = strcmp(left->id, right->id);
        return strcmp(spec->order, "desc") == 0 ? order > 0 : order < 0;
    }
    const int64_t left_value = strcmp(spec->sort_key, "score") == 0
                                   ? left->score : left->risk;
    const int64_t right_value = strcmp(spec->sort_key, "score") == 0
                                    ? right->score : right->risk;
    if (left_value != right_value) {
        return strcmp(spec->order, "desc") == 0 ? left_value > right_value
                                                : left_value < right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

static const char *parse_filter(char tokens[][MAX_TOKEN], int count, FilterSpec *spec) {
    OptionList options;
    if (lex_options(tokens, count, &options) != ST_OK) return "BAD_OPTION";
    const char *kinds[] = {"camera", "sensor", "gateway", "hub", "thermostat"};
    const char *statuses[] = {"active", "quarantined", "offline"};
    const char *sorts[] = {"id", "score", "risk"};
    const char *orders[] = {"asc", "desc"};
    spec->has_kind = false;
    spec->has_status = false;
    spec->min_score = 0;
    spec->max_score = MAX_SCORE;
    snprintf(spec->sort_key, sizeof(spec->sort_key), "%s", "id");
    snprintf(spec->order, sizeof(spec->order), "%s", "asc");
    spec->limit = 10;
    for (int index = 0; index < options.count; index++) {
        const char *key = options.items[index].key;
        const char *value = options.items[index].value;
        if (strcmp(key, "class") == 0) {
            if (!member(value, kinds, 5)) return "BAD_FILTER";
            spec->has_kind = true;
            snprintf(spec->kind, sizeof(spec->kind), "%s", value);
        } else if (strcmp(key, "status") == 0) {
            if (!member(value, statuses, 3)) return "BAD_FILTER";
            spec->has_status = true;
            snprintf(spec->status, sizeof(spec->status), "%s", value);
        } else if (strcmp(key, "min") == 0) {
            if (lex_parse_int(value, 0, MAX_SCORE, &spec->min_score) != ST_OK)
                return "BAD_FILTER";
        } else if (strcmp(key, "max") == 0) {
            if (lex_parse_int(value, 0, MAX_SCORE, &spec->max_score) != ST_OK)
                return "BAD_FILTER";
        } else if (strcmp(key, "sort") == 0) {
            if (!member(value, sorts, 3)) return "BAD_FILTER";
            snprintf(spec->sort_key, sizeof(spec->sort_key), "%s", value);
        } else if (strcmp(key, "order") == 0) {
            if (!member(value, orders, 2)) return "BAD_FILTER";
            snprintf(spec->order, sizeof(spec->order), "%s", value);
        } else if (strcmp(key, "limit") == 0) {
            if (lex_parse_int(value, 1, 50, &spec->limit) != ST_OK)
                return "BAD_FILTER";
        } else {
            return "BAD_FILTER";
        }
    }
    if (spec->min_score > spec->max_score) return "BAD_FILTER";
    return NULL;
}

const char *srch_handle(Registry *registry, char tokens[][MAX_TOKEN], int count) {
    FilterSpec spec;
    const char *error = parse_filter(tokens, count, &spec);
    if (error != NULL) return error;
    const int size = reg_size(registry);
    Device *matched = NULL;
    if (size > 0) {
        matched = malloc((size_t)size * sizeof(Device));
        if (matched == NULL) return "EMPTY";
    }
    int matched_count = 0;
    for (int index = 0; index < size; index++) {
        if (matches(&registry->items[index], &spec)) {
            matched[matched_count] = registry->items[index];
            matched_count++;
        }
    }
    for (int index = 1; index < matched_count; index++) {
        const Device current = matched[index];
        int move = index - 1;
        while (move >= 0 && before(&current, &matched[move], &spec)) {
            matched[move + 1] = matched[move];
            move--;
        }
        matched[move + 1] = current;
    }
    printf("OK FILTER count=%d\n", matched_count);
    for (int index = 0; index < matched_count && (int64_t)index < spec.limit; index++) {
        const Device *device = &matched[index];
        printf("DEV id=%s kind=%s score=%" PRId64 " status=%s risk=%" PRId64
               " scans=%" PRId64 "\n", device->id, device->kind, device->score,
               device->status, device->risk, device->scans);
    }
    free(matched);
    return NULL;
}
