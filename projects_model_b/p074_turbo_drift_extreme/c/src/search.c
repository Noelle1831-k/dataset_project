#include "common.h"

static StatusCode search_bad_argument(Response *response) {
    resp_clear(response);
    resp_addf(response, "ERR ARG");
    return ST_BAD_ARG;
}

static int compare_ranked(const void *left_value, const void *right_value) {
    const Driver *left = (const Driver *)left_value;
    const Driver *right = (const Driver *)right_value;
    if (left->best < right->best) {
        return 1;
    }
    if (left->best > right->best) {
        return -1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_filter(const Registry *registry, const LexFields *fields, Response *response) {
    const char *optional[] = {"car", "min_score"};
    const char *car_value = lex_field(fields, "car");
    const char *score_value = lex_field(fields, "min_score");
    char car[13];
    int64_t min_score = 0;
    int matches = 0;
    if (!lex_require(fields, NULL, 0, optional, 2)) {
        return search_bad_argument(response);
    }
    if (car_value != NULL && !dom_normalize_car(car_value, car)) {
        return search_bad_argument(response);
    }
    if (score_value != NULL && !lex_parse_i64(score_value, 0, 1000000, &min_score)) {
        return search_bad_argument(response);
    }
    resp_clear(response);
    for (int index = 0; index < registry->count; index++) {
        const Driver *driver = &registry->items[index];
        char line[RESP_LINE];
        if (car_value != NULL && strcmp(driver->car, car) != 0) {
            continue;
        }
        if (score_value != NULL && driver->best < min_score) {
            continue;
        }
        matches++;
        met_format_item(driver, line, sizeof(line));
        resp_addf(response, "%s", line);
    }
    resp_clear(response);
    resp_addf(response, "OK FILTER %d", matches);
    for (int index = 0; index < registry->count; index++) {
        const Driver *driver = &registry->items[index];
        char line[RESP_LINE];
        if (car_value != NULL && strcmp(driver->car, car) != 0) {
            continue;
        }
        if (score_value != NULL && driver->best < min_score) {
            continue;
        }
        met_format_item(driver, line, sizeof(line));
        resp_addf(response, "%s", line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const LexFields *fields, Response *response) {
    const char *optional[] = {"n"};
    const char *limit_value = lex_field(fields, "n");
    int64_t requested = 5;
    Driver ranked[REG_MAX];
    int count;
    if (!lex_require(fields, NULL, 0, optional, 1)) {
        return search_bad_argument(response);
    }
    if (limit_value != NULL && !lex_parse_i64(limit_value, 1, 64, &requested)) {
        return search_bad_argument(response);
    }
    count = reg_copy(registry, ranked, REG_MAX);
    qsort(ranked, (size_t)count, sizeof(Driver), compare_ranked);
    if (count > (int)requested) {
        count = (int)requested;
    }
    resp_clear(response);
    resp_addf(response, "OK LEADERBOARD %d", count);
    for (int index = 0; index < count; index++) {
        char line[RESP_LINE];
        met_format_rank(index + 1, &ranked[index], line, sizeof(line));
        resp_addf(response, "%s", line);
    }
    return ST_OK;
}
