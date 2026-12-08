#include "common.h"

static const char *filter_sounds[] = {"all", "kick", "snare", "hat", "clap", "tom"};
static const char *orders[] = {"id", "hits", "density", "velocity", "energy"};

int srch_score(const Pattern *pattern, const char *metric, const Config *config) {
    if (strcmp(metric, "hits") == 0) return dom_hits(pattern);
    if (strcmp(metric, "density") == 0) return dom_density(pattern);
    if (strcmp(metric, "velocity") == 0) return dom_avg_velocity(pattern);
    return dom_energy(pattern, config);
}

static bool better(const Pattern *left, const Pattern *right, const char *metric,
                   const Config *config) {
    int left_score = srch_score(left, metric, config);
    int right_score = srch_score(right, metric, config);
    if (left_score != right_score) return left_score > right_score;
    return strcmp(left->ident, right->ident) < 0;
}

void srch_rank(PatternList *list, const char *metric, const Config *config) {
    for (int index = 1; index < list->count; ++index) {
        const Pattern *key = list->items[index];
        int cursor = index - 1;
        while (cursor >= 0 && better(key, list->items[cursor], metric, config)) {
            list->items[cursor + 1] = list->items[cursor];
            cursor -= 1;
        }
        list->items[cursor + 1] = key;
    }
}

void srch_top(PatternList *list, int top) {
    if (top >= 0 && list->count > top) list->count = top;
}

StatusCode srch_filter(Registry *repo, const Fields *fields, const Config *config,
                       PatternList *out) {
    const char *sound = NULL;
    const char *order = NULL;
    bool present = false;
    int low = 0;
    int high = 64;
    int top = 0;
    StatusCode status = lex_choice(fields, "sound", filter_sounds, 6, "all", &sound);
    if (status != ST_OK) return status;
    status = lex_int(fields, "min_hits", 0, 64, false, &low, &present);
    if (status != ST_OK) return status;
    if (!present) low = 0;
    status = lex_int(fields, "max_hits", 0, 64, false, &high, &present);
    if (status != ST_OK) return status;
    if (!present) high = 64;
    if (high < low) return ST_RANGE;
    status = lex_choice(fields, "order", orders, 5, "id", &order);
    if (status != ST_OK) return status;
    status = lex_int(fields, "top", 1, 100, false, &top, &present);
    if (status != ST_OK) return status;
    PatternList source;
    source.count = 0;
    if (strcmp(sound, "all") == 0) reg_all(repo, &source);
    else reg_sound(repo, sound, &source);
    out->count = 0;
    for (int index = 0; index < source.count; ++index) {
        int hits = dom_hits(source.items[index]);
        if (hits >= low && hits <= high) out->items[out->count++] = source.items[index];
    }
    if (strcmp(order, "id") != 0) srch_rank(out, order, config);
    if (present) srch_top(out, top);
    return ST_OK;
}

void srch_render_row(const Pattern *pattern, const Config *config, char *out, size_t cap) {
    snprintf(out, cap,
             "PATTERN id=%s sound=%s steps=%d hits=%d density=%d velocity=%d energy=%d",
             pattern->ident, pattern->sound, pattern->steps, dom_hits(pattern),
             dom_density(pattern), dom_avg_velocity(pattern), dom_energy(pattern, config));
}
