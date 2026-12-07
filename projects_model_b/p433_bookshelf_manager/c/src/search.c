#include "common.h"

enum SortKey { SORT_RATING, SORT_YEAR, SORT_TITLE, SORT_ID };

static bool field_allowed(const char *key, const char *const *names, int count) {
    int index;
    for (index = 0; index < count; ++index) {
        if (strcmp(key, names[index]) == 0) return true;
    }
    return false;
}

static bool extra_fields(const FieldSet *fields, const char *const *names, int count) {
    int index;
    for (index = 0; index < fields->count; ++index) {
        if (!field_allowed(fields->items[index].key, names, count)) return true;
    }
    return false;
}

void srch_format_book(const Book *book, char *out, size_t cap) {
    snprintf(out, cap,
             "BOOK id=%s title=%s author=%s year=%" PRId64 " shelf=%s rating=%" PRId64 " note=%s",
             book->id, book->title, book->author, book->year,
             book->shelf, book->rating, book->note);
}

static int compare_for_sort(const Book *left, const Book *right, int key, bool desc) {
    int comparison = 0;
    if (key == SORT_ID) {
        comparison = strcmp(left->id, right->id);
        return desc ? -comparison : comparison;
    }
    if (key == SORT_RATING) {
        comparison = left->rating < right->rating ? -1 : left->rating > right->rating ? 1 : 0;
    } else if (key == SORT_YEAR) {
        comparison = left->year < right->year ? -1 : left->year > right->year ? 1 : 0;
    } else {
        comparison = strcmp(left->title, right->title);
    }
    if (comparison != 0) return desc ? -comparison : comparison;
    return strcmp(left->id, right->id);
}

static void insertion_sort(Book *items, size_t count, int key, bool desc) {
    size_t index;
    for (index = 1; index < count; ++index) {
        Book current = items[index];
        size_t hole = index;
        while (hole > 0 && compare_for_sort(&items[hole - 1], &current, key, desc) > 0) {
            items[hole] = items[hole - 1];
            --hole;
        }
        items[hole] = current;
    }
}

const char *srch_filter(Book *books, size_t count, const FieldSet *fields, LineBuffer *out) {
    const char *allowed[] = {"shelf", "rating_min", "year_min", "year_max", "sort", "order", "limit"};
    const Field *field;
    const char *shelf = NULL;
    NumResult rating;
    NumResult low;
    NumResult high;
    NumResult limit;
    int key = SORT_ID;
    bool desc = false;
    size_t index;
    Book *selected;
    if (extra_fields(fields, allowed, 7)) return "ERR ARG";
    field = fld_get_const(fields, "shelf");
    if (field != NULL) {
        if (!lex_valid_word(field->value, BOOK_SHELF_MAX)) return "ERR ARG";
        shelf = field->value;
    }
    field = fld_get_const(fields, "rating_min");
    rating = lex_parse_int(field == NULL ? "0" : field->value, RATING_MIN, RATING_MAX);
    if (rating.status != ST_OK) return rating.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
    field = fld_get_const(fields, "year_min");
    low = lex_parse_int(field == NULL ? "1000" : field->value, YEAR_MIN, YEAR_MAX);
    if (low.status != ST_OK) return low.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
    field = fld_get_const(fields, "year_max");
    high = lex_parse_int(field == NULL ? "2100" : field->value, YEAR_MIN, YEAR_MAX);
    if (high.status != ST_OK) return high.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
    if (low.value > high.value) return "ERR RANGE";
    field = fld_get_const(fields, "sort");
    if (field != NULL) {
        if (strcmp(field->value, "rating") == 0) key = SORT_RATING;
        else if (strcmp(field->value, "year") == 0) key = SORT_YEAR;
        else if (strcmp(field->value, "title") == 0) key = SORT_TITLE;
        else if (strcmp(field->value, "id") == 0) key = SORT_ID;
        else return "ERR ARG";
    }
    field = fld_get_const(fields, "order");
    if (field != NULL) {
        if (strcmp(field->value, "asc") == 0) desc = false;
        else if (strcmp(field->value, "desc") == 0) desc = true;
        else return "ERR ARG";
    }
    field = fld_get_const(fields, "limit");
    limit = lex_parse_int(field == NULL ? "100" : field->value, 1, 100);
    if (limit.status != ST_OK) return limit.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";

    selected = count == 0 ? NULL : (Book *)malloc(count * sizeof(Book));
    if (count > 0 && selected == NULL) return "ERR RANGE";
    size_t used = 0;
    for (index = 0; index < count; ++index) {
        const Book *book = &books[index];
        if ((shelf == NULL || strcmp(book->shelf, shelf) == 0) &&
            book->rating >= rating.value && book->year >= low.value && book->year <= high.value) {
            selected[used++] = *book;
        }
    }
    insertion_sort(selected, used, key, desc);
    if ((int64_t)used > limit.value) used = (size_t)limit.value;
    for (index = 0; index < used; ++index) {
        char row[LINE_CAP];
        srch_format_book(&selected[index], row, sizeof(row));
        if (!lb_add(out, row)) {
            free(selected);
            return "ERR RANGE";
        }
    }
    free(selected);
    return NULL;
}

static int compare_leader(const void *left, const void *right) {
    const Book *a = (const Book *)left;
    const Book *b = (const Book *)right;
    if (a->rating != b->rating) return a->rating > b->rating ? -1 : 1;
    if (a->year != b->year) return a->year > b->year ? -1 : 1;
    return strcmp(a->id, b->id);
}

const char *srch_leaderboard(Book *books, size_t count, const FieldSet *fields, LineBuffer *out) {
    const char *allowed[] = {"k", "shelf"};
    const Field *field;
    NumResult k;
    const char *shelf = NULL;
    Book *pool;
    size_t index;
    size_t used = 0;
    size_t shown;
    if (extra_fields(fields, allowed, 2)) return "ERR ARG";
    field = fld_get_const(fields, "k");
    k = lex_parse_int(field == NULL ? "10" : field->value, 1, 50);
    if (k.status != ST_OK) return k.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE";
    field = fld_get_const(fields, "shelf");
    if (field != NULL) {
        if (!lex_valid_word(field->value, BOOK_SHELF_MAX)) return "ERR ARG";
        shelf = field->value;
    }
    pool = count == 0 ? NULL : (Book *)malloc(count * sizeof(Book));
    if (count > 0 && pool == NULL) return "ERR RANGE";
    for (index = 0; index < count; ++index) {
        if (shelf == NULL || strcmp(books[index].shelf, shelf) == 0) {
            pool[used++] = books[index];
        }
    }
    qsort(pool, used, sizeof(Book), compare_leader);
    shown = used < (size_t)k.value ? used : (size_t)k.value;
    for (index = 0; index < shown; ++index) {
        char row[LINE_CAP];
        snprintf(row, sizeof(row),
                 "RANK %zu id=%s rating=%" PRId64 " year=%" PRId64 " shelf=%s title=%s",
                 index + 1, pool[index].id, pool[index].rating,
                 pool[index].year, pool[index].shelf, pool[index].title);
        if (!lb_add(out, row)) {
            free(pool);
            return "ERR RANGE";
        }
    }
    free(pool);
    return NULL;
}
