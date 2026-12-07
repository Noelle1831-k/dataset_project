#include "common.h"

static int cmp_skill(const void *left, const void *right) {
    const Athlete *a = left;
    const Athlete *b = right;
    if (a->skill != b->skill) return a->skill > b->skill ? -1 : 1;
    if (a->avail != b->avail) return a->avail > b->avail ? -1 : 1;
    return a->id < b->id ? -1 : (a->id > b->id);
}

static int cmp_avail(const void *left, const void *right) {
    const Athlete *a = left;
    const Athlete *b = right;
    if (a->avail != b->avail) return a->avail > b->avail ? -1 : 1;
    if (a->skill != b->skill) return a->skill > b->skill ? -1 : 1;
    return a->id < b->id ? -1 : (a->id > b->id);
}

static int cmp_id(const void *left, const void *right) {
    const Athlete *a = left;
    const Athlete *b = right;
    return a->id < b->id ? -1 : (a->id > b->id);
}

bool srch_best(const Registry *registry, const Athlete *subject,
               int64_t *partner, int64_t *avail_gap, int64_t *skill_gap) {
    bool found = false;
    for (size_t i = 0; i < registry->len; i += 1) {
        const Athlete *candidate = &registry->items[i];
        if (!dom_can_match(subject, candidate)) {
            continue;
        }
        int64_t ag = llabs(subject->avail - candidate->avail);
        int64_t sg = llabs(subject->skill - candidate->skill);
        bool better = !found || ag < *avail_gap;
        if (found && ag == *avail_gap) {
            better = sg < *skill_gap || (sg == *skill_gap && candidate->id < *partner);
        }
        if (better) {
            found = true;
            *partner = candidate->id;
            *avail_gap = ag;
            *skill_gap = sg;
        }
    }
    return found;
}

static int filter_key(const char *key) {
    static const char *keys[] = {"sport", "skill_min", "avail_min", "avail_max", "sort", "limit"};
    for (int i = 0; i < 6; i += 1) {
        if (strcmp(key, keys[i]) == 0) return i;
    }
    return -1;
}

int srch_parse_filter(char **args, int count, FilterSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    spec->skill_min = 1;
    spec->avail_min = 1;
    spec->avail_max = 40;
    snprintf(spec->sort_mode, sizeof(spec->sort_mode), "id");
    spec->limit = 50;
    bool seen[6] = {false, false, false, false, false, false};
    for (int i = 0; i < count; i += 1) {
        char *equal = strchr(args[i], '=');
        if (equal == NULL || equal == args[i] || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        *equal = '\0';
        char *key = args[i];
        char *raw = equal + 1;
        int index = filter_key(key);
        int64_t value = 0;
        if (index < 0 || seen[index]) {
            return ST_BAD_ARG;
        }
        seen[index] = true;
        if (index == 0) {
            if (!lex_sport(raw)) return ST_BAD_ARG;
            spec->has_sport = true;
            snprintf(spec->sport, sizeof(spec->sport), "%s", raw);
        } else if (index == 4) {
            if (strcmp(raw, "skill") != 0 && strcmp(raw, "avail") != 0 &&
                strcmp(raw, "id") != 0) return ST_BAD_ARG;
            snprintf(spec->sort_mode, sizeof(spec->sort_mode), "%s", raw);
        } else if (index == 5) {
            if (!lex_int(raw, 1, 50, &value)) return ST_BAD_ARG;
            spec->limit = value;
        } else {
            if (!lex_int(raw, 1, 40, &value)) return ST_BAD_ARG;
            if (index == 1) spec->skill_min = value;
            if (index == 2) spec->avail_min = value;
            if (index == 3) spec->avail_max = value;
        }
    }
    return spec->avail_min > spec->avail_max ? ST_BAD_ARG : ST_OK;
}

int srch_filter(const Registry *registry, const FilterSpec *spec,
                Athlete rows[], int max_rows) {
    size_t count = 0;
    Athlete *all = reg_all(registry, &count);
    if (count == 0) {
        free(all);
        return 0;
    }
    Athlete *selected = malloc(count * sizeof(Athlete));
    if (selected == NULL) {
        free(all);
        return 0;
    }
    size_t kept = 0;
    for (size_t i = 0; i < count; i += 1) {
        const Athlete *athlete = &all[i];
        if (spec->has_sport && strcmp(athlete->sport, spec->sport) != 0) continue;
        if (athlete->skill < spec->skill_min) continue;
        if (athlete->avail < spec->avail_min || athlete->avail > spec->avail_max) continue;
        selected[kept++] = *athlete;
    }
    if (strcmp(spec->sort_mode, "skill") == 0) qsort(selected, kept, sizeof(Athlete), cmp_skill);
    else if (strcmp(spec->sort_mode, "avail") == 0) qsort(selected, kept, sizeof(Athlete), cmp_avail);
    else qsort(selected, kept, sizeof(Athlete), cmp_id);
    int final_count = (int)kept;
    if ((int64_t)final_count > spec->limit) final_count = (int)spec->limit;
    if (final_count > max_rows) final_count = max_rows;
    for (int i = 0; i < final_count; i += 1) rows[i] = selected[i];
    free(selected);
    free(all);
    return final_count;
}
