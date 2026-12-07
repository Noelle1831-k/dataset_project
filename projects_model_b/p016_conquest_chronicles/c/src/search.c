#include "common.h"

static const char *read_number(const char *text, int64_t low, int64_t high,
                               int64_t *out) {
    LexStatus status = lex_bounded_int(text, low, high, out);
    if (status == LEX_RANGE) {
        return "RANGE";
    }
    if (status != LEX_OK) {
        return "SYNTAX";
    }
    return NULL;
}

const char *srch_decode_filter(const TokenList *tokens, int first,
                               FilterSpec *spec) {
    memset(spec, 0, sizeof(FilterSpec));
    for (int index = first; index < tokens->count; index++) {
        char key[WORD_LEN];
        char value[WORD_LEN];
        if (lex_split_pair(tokens->words[index], key, value) != LEX_OK) {
            return "SYNTAX";
        }
        const char *error = NULL;
        if (strcmp(key, "owner") == 0) {
            if (spec->has_owner) {
                return "ARG";
            }
            error = read_number(value, 0, 2, &spec->owner);
            spec->has_owner = true;
        } else if (strcmp(key, "terrain") == 0) {
            if (spec->has_terrain ||
                dom_decode_terrain(value, spec->terrain) != NULL) {
                return "ARG";
            }
            spec->has_terrain = true;
        } else if (strcmp(key, "min_garrison") == 0) {
            if (spec->has_min_garrison) {
                return "ARG";
            }
            error = read_number(value, 0, 1000000, &spec->min_garrison);
            spec->has_min_garrison = true;
        } else if (strcmp(key, "max_garrison") == 0) {
            if (spec->has_max_garrison) {
                return "ARG";
            }
            error = read_number(value, 0, 1000000, &spec->max_garrison);
            spec->has_max_garrison = true;
        } else if (strcmp(key, "min_resource") == 0) {
            if (spec->has_min_resource) {
                return "ARG";
            }
            error = read_number(value, 0, 1000000, &spec->min_resource);
            spec->has_min_resource = true;
        } else if (strcmp(key, "max_resource") == 0) {
            if (spec->has_max_resource) {
                return "ARG";
            }
            error = read_number(value, 0, 1000000, &spec->max_resource);
            spec->has_max_resource = true;
        } else if (strcmp(key, "min_tech") == 0) {
            if (spec->has_min_tech) {
                return "ARG";
            }
            error = read_number(value, 0, 1000000, &spec->min_tech);
            spec->has_min_tech = true;
        } else if (strcmp(key, "max_tech") == 0) {
            if (spec->has_max_tech) {
                return "ARG";
            }
            error = read_number(value, 0, 1000000, &spec->max_tech);
            spec->has_max_tech = true;
        } else {
            return "ARG";
        }
        if (error != NULL) {
            return error;
        }
    }
    return NULL;
}

bool srch_matches(const Province *province, const FilterSpec *spec) {
    if (spec->has_owner && province->owner != spec->owner) {
        return false;
    }
    if (spec->has_terrain && strcmp(province->terrain, spec->terrain) != 0) {
        return false;
    }
    if (spec->has_min_garrison && province->garrison < spec->min_garrison) {
        return false;
    }
    if (spec->has_max_garrison && province->garrison > spec->max_garrison) {
        return false;
    }
    if (spec->has_min_resource && province->resource < spec->min_resource) {
        return false;
    }
    if (spec->has_max_resource && province->resource > spec->max_resource) {
        return false;
    }
    if (spec->has_min_tech && province->tech < spec->min_tech) {
        return false;
    }
    if (spec->has_max_tech && province->tech > spec->max_tech) {
        return false;
    }
    return true;
}

int srch_render_filter(Registry *registry, const TokenList *tokens, int first,
                       const char **error) {
    FilterSpec spec;
    const char *decode_error = srch_decode_filter(tokens, first, &spec);
    if (decode_error != NULL) {
        *error = decode_error;
        return 0;
    }
    size_t matched = 0;
    for (size_t index = 0; index < registry->count; index++) {
        if (srch_matches(&registry->items[index], &spec)) {
            matched++;
        }
    }
    printf("COUNT %zu\n", matched);
    for (size_t index = 0; index < registry->count; index++) {
        Province *province = &registry->items[index];
        if (!srch_matches(province, &spec)) {
            continue;
        }
        printf("PROV %" PRId64 " %s %" PRId64 " %" PRId64 " %" PRId64
               " %" PRId64 "\n",
               province->pid, province->terrain, province->owner,
               province->garrison, province->resource, province->tech);
    }
    return 1;
}

static int compare_rank(const void *left, const void *right) {
    const Province *a = (const Province *)left;
    const Province *b = (const Province *)right;
    int64_t a_score = dom_score(a);
    int64_t b_score = dom_score(b);
    if (a_score != b_score) {
        return a_score > b_score ? -1 : 1;
    }
    if (a->garrison != b->garrison) {
        return a->garrison > b->garrison ? -1 : 1;
    }
    if (a->pid == b->pid) {
        return 0;
    }
    return a->pid < b->pid ? -1 : 1;
}

void srch_top(const Registry *registry, size_t limit, Province **out,
              size_t *count) {
    *out = NULL;
    *count = 0;
    if (registry->count == 0) {
        return;
    }
    Province *ranked = (Province *)malloc(registry->count * sizeof(Province));
    if (ranked == NULL) {
        return;
    }
    memcpy(ranked, registry->items, registry->count * sizeof(Province));
    qsort(ranked, registry->count, sizeof(Province), compare_rank);
    size_t keep = registry->count < limit ? registry->count : limit;
    *out = ranked;
    *count = keep;
}
