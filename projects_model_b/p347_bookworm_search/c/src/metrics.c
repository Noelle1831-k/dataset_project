#include "common.h"

static const char *const STATUS_KEYS[] = {"available", "borrowed", "wishlist", "lost"};
static const int STATUS_KEY_COUNT = 4;

static int cmp_rating(const void *pa, const void *pb) {
    int64_t left = *(const int64_t *)pa;
    int64_t right = *(const int64_t *)pb;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

StatusCode met_evaluate(const Book *books, size_t count, int64_t *count_out, int64_t *mean_out,
                        int64_t *median_out, int64_t *p90_out, int64_t *outliers_out,
                        int64_t *pages_out, char *top_genre, size_t cap, int64_t *top_hits) {
    if (count == 0) {
        return ST_EMPTY;
    }
    int64_t *ratings = (int64_t *)malloc(count * sizeof(int64_t));
    if (ratings == NULL) {
        return ST_RANGE;
    }
    for (size_t i = 0; i < count; i++) {
        ratings[i] = books[i].rating;
    }
    qsort(ratings, count, sizeof(int64_t), cmp_rating);
    int64_t total = 0;
    for (size_t i = 0; i < count; i++) {
        total += ratings[i];
    }
    int64_t n = (int64_t)count;
    int64_t mean = total / n;
    int64_t median = n % 2 == 1 ? ratings[n / 2]
                                : (ratings[n / 2 - 1] + ratings[n / 2]) / 2;
    int64_t index = (90 * n + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= n) {
        index = n - 1;
    }
    int64_t p90 = ratings[index];
    int64_t outliers = 0;
    for (size_t i = 0; i < count; i++) {
        if (ratings[i] < mean - 200 || ratings[i] > mean + 200) {
            outliers++;
        }
    }
    int64_t pages = 0;
    for (size_t i = 0; i < count; i++) {
        pages += books[i].pages;
    }
    char genres[64][41];
    int64_t hits[64];
    int glen = 0;
    for (size_t i = 0; i < count; i++) {
        const char *name = books[i].genre;
        bool seen = false;
        for (int j = 0; j < glen; j++) {
            if (strcmp(genres[j], name) == 0) {
                hits[j]++;
                seen = true;
            }
        }
        if (!seen && glen < 64) {
            memcpy(genres[glen], name, strlen(name) + 1);
            hits[glen] = 1;
            glen++;
        }
    }
    int64_t best_hits = -1;
    char best[41];
    best[0] = '\0';
    for (int j = 0; j < glen; j++) {
        if (hits[j] > best_hits || (hits[j] == best_hits && strcmp(genres[j], best) < 0)) {
            best_hits = hits[j];
            memcpy(best, genres[j], strlen(genres[j]) + 1);
        }
    }
    free(ratings);
    if (best_hits < 0) {
        memcpy(best, "-", 2);
        best_hits = 0;
    }
    if (strlen(best) >= cap) {
        return ST_RANGE;
    }
    memcpy(top_genre, best, strlen(best) + 1);
    *count_out = n;
    *mean_out = mean;
    *median_out = median;
    *p90_out = p90;
    *pages_out = pages;
    *outliers_out = outliers;
    *top_hits = best_hits;
    return ST_OK;
}

StatusCode met_report(const Registry *reg, TokenList *tokens, LineBuf *out) {
    char *keys[LEX_MAX_TOKENS];
    char *values[LEX_MAX_TOKENS];
    int count = tokens->count;
    bool has_genre = false;
    bool has_status = false;
    char genre[41];
    char status[16];
    for (int i = 0; i < count; i++) {
        if (!lex_kv(tokens->items[i], &keys[i], &values[i])) {
            return ST_SYNTAX;
        }
        if (strcmp(keys[i], "genre") == 0) {
            if (has_genre) {
                return ST_BAD_ARG;
            }
            char buffer[128];
            size_t len = strlen(values[i]);
            if (len >= sizeof(buffer)) {
                return ST_BAD_ARG;
            }
            memcpy(buffer, values[i], len + 1);
            lex_trim(buffer);
            lex_lower(buffer);
            if (buffer[0] == '\0' || strlen(buffer) >= sizeof(genre)) {
                return ST_BAD_ARG;
            }
            memcpy(genre, buffer, strlen(buffer) + 1);
            has_genre = true;
        } else if (strcmp(keys[i], "status") == 0) {
            if (has_status) {
                return ST_BAD_ARG;
            }
            char buffer[64];
            size_t len = strlen(values[i]);
            if (len >= sizeof(buffer)) {
                return ST_BAD_ARG;
            }
            memcpy(buffer, values[i], len + 1);
            lex_trim(buffer);
            lex_lower(buffer);
            if (!lex_in_list(buffer, STATUS_KEYS, STATUS_KEY_COUNT)) {
                return ST_BAD_ARG;
            }
            memcpy(status, buffer, strlen(buffer) + 1);
            has_status = true;
        } else {
            return ST_BAD_ARG;
        }
    }
    size_t total = reg_count(reg);
    Book *chosen = (Book *)malloc((total == 0 ? 1 : total) * sizeof(Book));
    if (chosen == NULL) {
        return ST_RANGE;
    }
    size_t kept = 0;
    for (size_t i = 0; i < total; i++) {
        const Book *book = reg_at(reg, i);
        if (book == NULL) {
            continue;
        }
        if (has_genre && strcmp(book->genre, genre) != 0) {
            continue;
        }
        if (has_status && strcmp(book->status, status) != 0) {
            continue;
        }
        chosen[kept] = *book;
        kept++;
    }
    if (kept == 0) {
        free(chosen);
        return ST_EMPTY;
    }
    int64_t n = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t outliers = 0;
    int64_t pages = 0;
    int64_t top_hits = 0;
    char top_genre[41];
    StatusCode code = met_evaluate(chosen, kept, &n, &mean, &median, &p90, &outliers,
                                   &pages, top_genre, sizeof(top_genre), &top_hits);
    free(chosen);
    if (code != ST_OK) {
        return code;
    }
    lines_pushf(out, "COUNT %" PRIi64, n);
    lines_pushf(out, "RATING_MEAN %" PRIi64, mean);
    lines_pushf(out, "RATING_MEDIAN %" PRIi64, median);
    lines_pushf(out, "RATING_P90 %" PRIi64, p90);
    lines_pushf(out, "OUTLIERS %" PRIi64, outliers);
    lines_pushf(out, "PAGES_TOTAL %" PRIi64, pages);
    lines_pushf(out, "TOP_GENRE %s|%" PRIi64, top_genre, top_hits);
    return ST_OK;
}
