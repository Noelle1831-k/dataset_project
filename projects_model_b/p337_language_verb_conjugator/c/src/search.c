#include "common.h"

static bool common_valid(const Parsed *input, const char *const *extra, int extra_count) {
    for (int i = 0; i < input->count; ++i) {
        const char *key = input->keys[i];
        bool allowed = strcmp(key, "mode") == 0 || strcmp(key, "lang") == 0 ||
                       strcmp(key, "group") == 0 || strcmp(key, "irregular") == 0 ||
                       strcmp(key, "min_score") == 0;
        for (int j = 0; j < extra_count; ++j) {
            if (strcmp(key, extra[j]) == 0) allowed = true;
        }
        if (!allowed) return false;
    }
    const char *lang = lex_value(input, "lang");
    const char *group = lex_value(input, "group");
    if (lang != NULL && strcmp(lang, "es") != 0 && strcmp(lang, "fr") != 0) return false;
    if (lang != NULL && group != NULL && !dom_group_valid(lang, group)) return false;
    return true;
}

static int id_compare(const void *left, const void *right) {
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

static int rank_compare(const void *left, const void *right) {
    const Verb *a = *(const Verb *const *)left;
    const Verb *b = *(const Verb *const *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

static void make_ids_line(Output *out, const char *prefix, const char **ids, int count) {
    char joined[768];
    size_t used = 0;
    joined[0] = '\0';
    for (int i = 0; i < count; ++i) {
        int written = snprintf(joined + used, sizeof(joined) - used, "%s%s",
                               i ? "," : "", ids[i]);
        if (written < 0 || (size_t)written >= sizeof(joined) - used) break;
        used += (size_t)written;
    }
    snprintf(out->lines[0], OUT_LINE_LEN, "%s n=%d ids=%s", prefix, count, joined);
    out->count = 1;
}

static void search_filter(Registry *reg, const Parsed *input, Output *out) {
    if (!common_valid(input, NULL, 0)) return out_error(out, ST_BAD_ARG);
    const char *lang = lex_value(input, "lang");
    const char *group = lex_value(input, "group");
    int irregular = 0;
    int minimum = 0;
    bool has_irregular = lex_value(input, "irregular") != NULL;
    bool has_minimum = lex_value(input, "min_score") != NULL;
    if (has_irregular && lex_int(input, "irregular", 0, 1, &irregular) != ST_OK) {
        return out_error(out, ST_BAD_ARG);
    }
    if (has_minimum && lex_int(input, "min_score", 0, 100000, &minimum) != ST_OK) {
        return out_error(out, ST_BAD_ARG);
    }
    const char **ids = (const char **)malloc((size_t)reg->count * sizeof(char *));
    if (ids == NULL && reg->count > 0) return out_error(out, ST_BAD_ARG);
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Verb *verb = &reg->items[i];
        if (lang != NULL && strcmp(verb->lang, lang) != 0) continue;
        if (group != NULL && strcmp(verb->group, group) != 0) continue;
        if (has_irregular && verb->irregular != irregular) continue;
        if (has_minimum && verb->score < minimum) continue;
        ids[count++] = verb->ident;
    }
    qsort(ids, (size_t)count, sizeof(char *), id_compare);
    make_ids_line(out, "OK FILTER", ids, count);
    free(ids);
}

static void search_rank(Registry *reg, const Parsed *input, Output *out) {
    const char *extra[] = {"k"};
    if (!common_valid(input, extra, 1) || lex_value(input, "k") == NULL) {
        return out_error(out, ST_BAD_ARG);
    }
    int limit = 0;
    if (lex_int(input, "k", 1, 50, &limit) != ST_OK) return out_error(out, ST_BAD_ARG);
    const char *lang = lex_value(input, "lang");
    const char *group = lex_value(input, "group");
    const Verb **candidates = (const Verb **)malloc((size_t)reg->count * sizeof(Verb *));
    if (candidates == NULL && reg->count > 0) return out_error(out, ST_BAD_ARG);
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Verb *verb = &reg->items[i];
        if (lang != NULL && strcmp(verb->lang, lang) != 0) continue;
        if (group != NULL && strcmp(verb->group, group) != 0) continue;
        candidates[count++] = verb;
    }
    qsort(candidates, (size_t)count, sizeof(Verb *), rank_compare);
    if (count > limit) count = limit;
    const char **ids = (const char **)malloc((size_t)count * sizeof(char *));
    if (ids == NULL && count > 0) {
        free(candidates);
        return out_error(out, ST_BAD_ARG);
    }
    for (int i = 0; i < count; ++i) ids[i] = candidates[i]->ident;
    make_ids_line(out, "OK RANK", ids, count);
    free(ids);
    free(candidates);
}

static void search_view(Registry *reg, const Parsed *input, Output *out) {
    const char *extra[] = {"id", "tense"};
    if (!common_valid(input, extra, 2) || lex_value(input, "id") == NULL) {
        return out_error(out, ST_BAD_ARG);
    }
    const char *ident = lex_value(input, "id");
    const char *tense = lex_value(input, "tense");
    if (tense == NULL) tense = "PRESENT";
    if (!lex_valid_id(ident) ||
        (strcmp(tense, "PRESENT") != 0 && strcmp(tense, "PAST") != 0)) {
        return out_error(out, ST_BAD_ARG);
    }
    Verb *verb = reg_find(reg, ident);
    if (verb == NULL) return out_error(out, ST_NOT_FOUND);
    out->count = 0;
    snprintf(out->lines[0], OUT_LINE_LEN, "OK VIEW id=%s verb=%s lang=%s group=%s mastery=%s",
             verb->ident, verb->lemma, verb->lang, verb->group, dom_mastery(verb->score));
    out->count = 1;
    for (int person = 1; person <= 6; ++person) {
        char form[64];
        if (!dom_conjugate(verb, tense, person, form, sizeof(form))) break;
        snprintf(out->lines[out->count], OUT_LINE_LEN,
                 "FORM person=%d tense=%s value=%s", person, tense, form);
        out->count++;
    }
}

void srch_handle(Registry *reg, const Parsed *input, Output *out) {
    const char *mode = lex_value(input, "mode");
    if (mode == NULL) return out_error(out, ST_BAD_ARG);
    if (strcmp(mode, "filter") == 0) search_filter(reg, input, out);
    else if (strcmp(mode, "rank") == 0) search_rank(reg, input, out);
    else if (strcmp(mode, "view") == 0) search_view(reg, input, out);
    else out_error(out, ST_BAD_ARG);
}
