#include "common.h"

typedef struct {
    bool has_id;
    char id[QL_MAX_ID + 1];
    bool has_category;
    char category[QL_MAX_CATEGORY + 1];
    bool has_level;
    int level;
    bool has_max_minutes;
    int max_minutes;
    bool has_min_rating;
    int min_rating;
    bool has_format;
    char format[QL_MAX_FORMAT];
} FilterSpec;

static int compare_qsort(const void *left, const void *right) {
    return dom_compare((const Entity *)left, (const Entity *)right);
}

static StatusCode parse_filter(const Command *command, FilterSpec *spec) {
    StatusCode status = ST_OK;
    memset(spec, 0, sizeof(*spec));
    status = lex_name(command, "id", QL_MAX_ID, false, spec->id);
    if (status != ST_OK) return status;
    spec->has_id = lex_has(command, "id");
    status = lex_name(command, "category", QL_MAX_CATEGORY, false, spec->category);
    if (status != ST_OK) return status;
    spec->has_category = lex_has(command, "category");
    status = lex_int(command, "level", 1, 5, false, 0, &spec->level);
    if (status != ST_OK) return status;
    spec->has_level = lex_has(command, "level");
    status = lex_int(command, "max_minutes", 1, 600, false, 0, &spec->max_minutes);
    if (status != ST_OK) return status;
    spec->has_max_minutes = lex_has(command, "max_minutes");
    status = lex_int(command, "min_rating", 0, 10000, false, 0, &spec->min_rating);
    if (status != ST_OK) return status;
    spec->has_min_rating = lex_has(command, "min_rating");
    status = dom_parse_format(command, false, spec->format);
    if (status != ST_OK) return status;
    spec->has_format = lex_has(command, "format");
    return ST_OK;
}

static bool matches(const Entity *entry, const FilterSpec *spec) {
    if (spec->has_id && strcmp(entry->id, spec->id) != 0) return false;
    if (spec->has_category && strcmp(entry->category, spec->category) != 0) return false;
    if (spec->has_level && entry->level != spec->level) return false;
    if (spec->has_max_minutes && entry->minutes > spec->max_minutes) return false;
    if (spec->has_min_rating && entry->rating < spec->min_rating) return false;
    if (spec->has_format && strcmp(entry->format, spec->format) != 0) return false;
    return true;
}

static StatusCode collect_matches(const Registry *registry, const FilterSpec *spec,
                                  Entity **matches_out, size_t *count_out) {
    size_t index = 0;
    size_t count = 0;
    size_t capacity = reg_size(registry) > 0 ? reg_size(registry) : 1;
    Entity *found_items = (Entity *)malloc(capacity * sizeof(Entity));
    if (found_items == NULL) return ST_BAD_ARG;
    for (index = 0; index < registry->len; ++index) {
        if (matches(&registry->items[index], spec)) {
            found_items[count] = registry->items[index];
            count += 1;
        }
    }
    qsort(found_items, count, sizeof(Entity), compare_qsort);
    *matches_out = found_items;
    *count_out = count;
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, const Command *command, Outcome *out) {
    FilterSpec spec;
    Entity *matches = NULL;
    size_t count = 0;
    size_t index = 0;
    char line[QL_LINE];
    StatusCode status = parse_filter(command, &spec);
    if (status != ST_OK) return status;
    status = collect_matches(registry, &spec, &matches, &count);
    if (status != ST_OK) return status;
    snprintf(line, sizeof(line), "OK FILTER count=%zu", count);
    out_push(out, line);
    for (index = 0; index < count; ++index) {
        dom_render_item(&matches[index], line, sizeof(line));
        out_push(out, line);
    }
    free(matches);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Command *command, Outcome *out) {
    int top = 5;
    bool has_category = false;
    char category[QL_MAX_CATEGORY + 1];
    size_t index = 0;
    size_t count = 0;
    size_t capacity = reg_size(registry) > 0 ? reg_size(registry) : 1;
    Entity *ranked = NULL;
    char line[QL_LINE];
    StatusCode status = lex_int(command, "top", 1, 50, false, 5, &top);
    if (status != ST_OK) return status;
    status = lex_name(command, "category", QL_MAX_CATEGORY, false, category);
    if (status != ST_OK) return status;
    has_category = lex_has(command, "category");
    ranked = (Entity *)malloc(capacity * sizeof(Entity));
    if (ranked == NULL) return ST_BAD_ARG;
    for (index = 0; index < registry->len; ++index) {
        if (has_category
            && strcmp(registry->items[index].category, category) != 0) continue;
        ranked[count] = registry->items[index];
        count += 1;
    }
    qsort(ranked, count, sizeof(Entity), compare_qsort);
    if (count > (size_t)top) count = (size_t)top;
    snprintf(line, sizeof(line), "OK LEADERBOARD count=%zu", count);
    out_push(out, line);
    for (index = 0; index < count; ++index) {
        snprintf(line, sizeof(line), "RANK rank=%zu id=%s score=%" PRId64,
                 index + 1, ranked[index].id, dom_score(&ranked[index]));
        out_push(out, line);
    }
    free(ranked);
    return ST_OK;
}
