#include "common.h"

typedef struct {
    const char *modality;
    const char *region;
    const char *status;
    bool has_min;
    bool has_max;
    int64_t min_score;
    int64_t max_score;
} SearchFilter;

static StatusCode parse_filter(const Fields *fields, SearchFilter *filter) {
    memset(filter, 0, sizeof(*filter));
    filter->modality = lex_value(fields, "modality");
    filter->region = lex_value(fields, "region");
    filter->status = lex_value(fields, "status");
    if (filter->modality != NULL &&
        !dom_in_list(filter->modality, DOM_MODALITIES, 4)) {
        return ST_BAD_ARG;
    }
    if (filter->region != NULL &&
        !dom_in_list(filter->region, DOM_REGIONS, 5)) {
        return ST_BAD_ARG;
    }
    if (filter->status != NULL && strcmp(filter->status, "REGISTERED") != 0 &&
        strcmp(filter->status, "ANALYZED") != 0) {
        return ST_BAD_ARG;
    }
    const char *minimum = lex_value(fields, "minScore");
    if (minimum != NULL) {
        if (!lex_decode_uint(minimum, &filter->min_score)) {
            return ST_BAD_ARG;
        }
        filter->has_min = true;
    }
    const char *maximum = lex_value(fields, "maxScore");
    if (maximum != NULL) {
        if (!lex_decode_uint(maximum, &filter->max_score)) {
            return ST_BAD_ARG;
        }
        filter->has_max = true;
    }
    int64_t low = filter->has_min ? filter->min_score : 0;
    int64_t high = filter->has_max ? filter->max_score : 9999;
    return low > high ? ST_RANGE : ST_OK;
}

static bool matches(const Study *study, const SearchFilter *filter) {
    int64_t score = dom_score(study);
    if (filter->modality != NULL &&
        strcmp(study->modality, filter->modality) != 0) {
        return false;
    }
    if (filter->region != NULL && strcmp(study->region, filter->region) != 0) {
        return false;
    }
    if (filter->status != NULL &&
        strcmp(dom_status(study), filter->status) != 0) {
        return false;
    }
    if (filter->has_min && score < filter->min_score) {
        return false;
    }
    if (filter->has_max && score > filter->max_score) {
        return false;
    }
    return true;
}

StatusCode srch_filter(const Registry *registry, const Fields *fields,
                       LineBuffer *out) {
    SearchFilter filter;
    StatusCode status = parse_filter(fields, &filter);
    if (status != ST_OK) {
        return status;
    }
    Study rows[MAX_STUDIES];
    int count = reg_studies(registry, rows, MAX_STUDIES);
    int matched = 0;
    for (int index = 0; index < count; index++) {
        if (matches(&rows[index], &filter)) {
            rows[matched++] = rows[index];
        }
    }
    met_reset(out);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK FILTER count=%d", matched);
    met_add(out, line);
    for (int index = 0; index < matched; index++) {
        const Study *study = &rows[index];
        int64_t score = dom_score(study);
        snprintf(line, sizeof(line),
                 "STUDY id=%s modality=%s region=%s quality=%" PRId64
                 " score=%" PRId64 " grade=%s status=%s",
                 study->ident, study->modality, study->region, study->quality,
                 score, dom_grade(score), dom_status(study));
        met_add(out, line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, int64_t top,
                            const Fields *fields, LineBuffer *out) {
    SearchFilter filter;
    StatusCode status = parse_filter(fields, &filter);
    if (status != ST_OK) {
        return status;
    }
    Study rows[MAX_STUDIES];
    int count = reg_studies(registry, rows, MAX_STUDIES);
    int matched = 0;
    for (int index = 0; index < count; index++) {
        if (matches(&rows[index], &filter)) {
            rows[matched++] = rows[index];
        }
    }
    if (matched == 0) {
        return ST_EMPTY;
    }
    int shown = top < (int64_t)matched ? (int)top : matched;
    met_reset(out);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK LEADERBOARD count=%d", shown);
    met_add(out, line);
    for (int index = 0; index < shown; index++) {
        const Study *study = &rows[index];
        int64_t score = dom_score(study);
        snprintf(line, sizeof(line),
                 "RANK n=%d id=%s modality=%s score=%" PRId64
                 " grade=%s", index + 1, study->ident, study->modality,
                 score, dom_grade(score));
        met_add(out, line);
    }
    return ST_OK;
}
