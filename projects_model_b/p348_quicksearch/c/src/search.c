#include "common.h"

static bool decode_optional(const Pair *pairs, int count, const char *key,
                            int64_t low, int64_t high, bool *present,
                            int64_t *value, StatusCode *status) {
    int index = lex_pair_find(pairs, count, key);
    if (index < 0) {
        return true;
    }
    *present = true;
    return lex_decode_int(pairs[index].value, low, high, value, status);
}

StatusCode srch_parse_search(const Pair *pairs, int count, SearchSpec *spec) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(pairs[index].key, "query") != 0 &&
            strcmp(pairs[index].key, "limit") != 0) {
            return ST_BAD_ARG;
        }
    }
    int query_index = lex_pair_find(pairs, count, "query");
    if (query_index < 0 || !lex_valid_text(pairs[query_index].value, 48)) {
        return ST_BAD_ARG;
    }
    lex_lower(pairs[query_index].value, spec->query, sizeof(spec->query));
    int limit_index = lex_pair_find(pairs, count, "limit");
    int64_t limit = 5;
    StatusCode status = ST_OK;
    if (limit_index >= 0 &&
        !lex_decode_int(pairs[limit_index].value, 1, 50, &limit, &status)) {
        return status;
    }
    spec->limit = (int)limit;
    return ST_OK;
}

static bool contains_ci(const char *haystack, const char *needle) {
    size_t hay_length = strlen(haystack);
    size_t needle_length = strlen(needle);
    if (needle_length == 0) {
        return true;
    }
    for (size_t start = 0; start + needle_length <= hay_length; start += 1) {
        bool equal = true;
        for (size_t offset = 0; offset < needle_length; offset += 1) {
            if ((char)tolower((unsigned char)haystack[start + offset]) !=
                (char)tolower((unsigned char)needle[offset])) {
                equal = false;
                break;
            }
        }
        if (equal) {
            return true;
        }
    }
    return false;
}

static int64_t relevance(const Book *book, const char *query, char *title_lower,
                         size_t capacity) {
    char author_lower[MAX_AUTHOR_LEN + 1];
    char genre_lower[MAX_GENRE_LEN + 1];
    lex_lower(book->title, title_lower, capacity);
    lex_lower(book->author, author_lower, sizeof(author_lower));
    lex_lower(book->genre, genre_lower, sizeof(genre_lower));
    int64_t score = 0;
    if (contains_ci(title_lower, query)) {
        score += 1000;
    }
    if (contains_ci(author_lower, query)) {
        score += 500;
    }
    if (contains_ci(genre_lower, query)) {
        score += 300;
    }
    if (strcmp(query, title_lower) == 0) {
        score += 200;
    }
    return score;
}

static bool ranked_before(const RankedBook *left, const RankedBook *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->book.rating != right->book.rating) {
        return left->book.rating > right->book.rating;
    }
    return left->book.id < right->book.id;
}

int srch_search(const Book *books, int count, const SearchSpec *spec,
                RankedBook *output) {
    int hits = 0;
    char title_lower[MAX_TITLE_LEN + 1];
    for (int index = 0; index < count && hits < REG_MAX_BOOKS; index += 1) {
        int64_t score = relevance(&books[index], spec->query, title_lower,
                                  sizeof(title_lower));
        if (score > 0) {
            output[hits].book = books[index];
            output[hits].score = score;
            hits += 1;
        }
    }
    for (int index = 1; index < hits; index += 1) {
        RankedBook current = output[index];
        int position = index;
        while (position > 0 && ranked_before(&current, &output[position - 1])) {
            output[position] = output[position - 1];
            position -= 1;
        }
        output[position] = current;
    }
    if (spec->limit < hits) {
        return spec->limit;
    }
    return hits;
}

StatusCode srch_parse_filter(const Pair *pairs, int count, FilterSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    strcpy(spec->sort, "rating");
    strcpy(spec->order, "desc");
    spec->limit = 20;
    for (int index = 0; index < count; index += 1) {
        const char *key = pairs[index].key;
        bool allowed = strcmp(key, "genre") == 0 || strcmp(key, "year_min") == 0 ||
                       strcmp(key, "year_max") == 0 || strcmp(key, "min_words") == 0 ||
                       strcmp(key, "max_words") == 0 || strcmp(key, "min_rating") == 0 ||
                       strcmp(key, "sort") == 0 || strcmp(key, "order") == 0 ||
                       strcmp(key, "limit") == 0;
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    int genre_index = lex_pair_find(pairs, count, "genre");
    if (genre_index >= 0) {
        if (!lex_valid_text(pairs[genre_index].value, MAX_GENRE_LEN)) {
            return ST_BAD_ARG;
        }
        spec->has_genre = true;
        lex_lower(pairs[genre_index].value, spec->genre, sizeof(spec->genre));
    }
    StatusCode status = ST_OK;
    if (!decode_optional(pairs, count, "year_min", 0, 9999, &spec->has_year_min,
                         &spec->year_min, &status) ||
        !decode_optional(pairs, count, "year_max", 0, 9999, &spec->has_year_max,
                         &spec->year_max, &status) ||
        !decode_optional(pairs, count, "min_words", 0, 10000000,
                         &spec->has_min_words, &spec->min_words, &status) ||
        !decode_optional(pairs, count, "max_words", 0, 10000000,
                         &spec->has_max_words, &spec->max_words, &status) ||
        !decode_optional(pairs, count, "min_rating", 0, 10000,
                         &spec->has_min_rating, &spec->min_rating, &status)) {
        return status;
    }
    int sort_index = lex_pair_find(pairs, count, "sort");
    if (sort_index >= 0) {
        if (!dom_valid_sort(pairs[sort_index].value)) {
            return ST_BAD_ARG;
        }
        memcpy(spec->sort, pairs[sort_index].value,
               strlen(pairs[sort_index].value) + 1);
    }
    int order_index = lex_pair_find(pairs, count, "order");
    if (order_index >= 0) {
        if (!dom_valid_order(pairs[order_index].value)) {
            return ST_BAD_ARG;
        }
        memcpy(spec->order, pairs[order_index].value,
               strlen(pairs[order_index].value) + 1);
    }
    int limit_index = lex_pair_find(pairs, count, "limit");
    int64_t limit = 20;
    if (limit_index >= 0 &&
        !lex_decode_int(pairs[limit_index].value, 1, 100, &limit, &status)) {
        return status;
    }
    spec->limit = (int)limit;
    if (spec->has_year_min && spec->has_year_max &&
        spec->year_min > spec->year_max) {
        return ST_RANGE;
    }
    if (spec->has_min_words && spec->has_max_words &&
        spec->min_words > spec->max_words) {
        return ST_RANGE;
    }
    return ST_OK;
}

static bool matches(const Book *book, const FilterSpec *spec) {
    char genre_lower[MAX_GENRE_LEN + 1];
    if (spec->has_genre) {
        lex_lower(book->genre, genre_lower, sizeof(genre_lower));
        if (strcmp(genre_lower, spec->genre) != 0) {
            return false;
        }
    }
    if (spec->has_year_min && book->year < spec->year_min) {
        return false;
    }
    if (spec->has_year_max && book->year > spec->year_max) {
        return false;
    }
    if (spec->has_min_words && book->words < spec->min_words) {
        return false;
    }
    if (spec->has_max_words && book->words > spec->max_words) {
        return false;
    }
    if (spec->has_min_rating && book->rating < spec->min_rating) {
        return false;
    }
    return true;
}

static bool book_before(const Book *left, const Book *right,
                        const FilterSpec *spec) {
    bool descending = strcmp(spec->order, "desc") == 0;
    if (strcmp(spec->sort, "title") == 0) {
        char left_lower[MAX_TITLE_LEN + 1];
        char right_lower[MAX_TITLE_LEN + 1];
        lex_lower(left->title, left_lower, sizeof(left_lower));
        lex_lower(right->title, right_lower, sizeof(right_lower));
        int comparison = strcmp(left_lower, right_lower);
        if (comparison != 0) {
            return descending ? comparison > 0 : comparison < 0;
        }
    } else {
        int64_t left_value = left->id;
        int64_t right_value = right->id;
        if (strcmp(spec->sort, "rating") == 0) {
            left_value = left->rating;
            right_value = right->rating;
        } else if (strcmp(spec->sort, "year") == 0) {
            left_value = left->year;
            right_value = right->year;
        } else if (strcmp(spec->sort, "words") == 0) {
            left_value = left->words;
            right_value = right->words;
        }
        if (left_value != right_value) {
            return descending ? left_value > right_value : left_value < right_value;
        }
    }
    return left->id < right->id;
}

int srch_filter(const Book *books, int count, const FilterSpec *spec,
                Book *output) {
    int selected = 0;
    for (int index = 0; index < count && selected < REG_MAX_BOOKS; index += 1) {
        if (matches(&books[index], spec)) {
            output[selected++] = books[index];
        }
    }
    for (int index = 1; index < selected; index += 1) {
        Book current = output[index];
        int position = index;
        while (position > 0 && book_before(&current, &output[position - 1], spec)) {
            output[position] = output[position - 1];
            position -= 1;
        }
        output[position] = current;
    }
    if (spec->limit < selected) {
        return spec->limit;
    }
    return selected;
}
