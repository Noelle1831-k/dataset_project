#include "common.h"

static const char *SEARCH_KEYS[] = {"book", "chapter_min", "chapter_max", "kind", "q", "sort", "order", "limit"};

static int primary_compare(const Note *left, const Note *right, int field) {
    if (field == 0) return strcmp(left->id, right->id) < 0 ? -1 : (strcmp(left->id, right->id) > 0 ? 1 : 0);
    int64_t a = field == 1 ? left->chapter : (field == 2 ? dom_chars(left) : left->weight);
    int64_t b = field == 1 ? right->chapter : (field == 2 ? dom_chars(right) : right->weight);
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static bool comes_before(const Note *left, const Note *right, int field, bool descending) {
    int comparison = primary_compare(left, right, field);
    if (descending) comparison = -comparison;
    if (comparison != 0) return comparison < 0;
    return strcmp(left->id, right->id) < 0;
}

static void sort_matches(const Note **matches, int count, int field, bool descending) {
    for (int i = 1; i < count; i++) {
        const Note *key = matches[i];
        int j = i - 1;
        while (j >= 0 && !comes_before(matches[j], key, field, descending)) {
            matches[j + 1] = matches[j];
            j--;
        }
        matches[j + 1] = key;
    }
}

StatusCode srch_search(const Registry *registry, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, SEARCH_KEYS, 8);
    if (status != ST_OK) return status;
    char kind[16] = "";
    char sort[16];
    char order[16];
    char query[65] = "";
    if (lex_has(line, "kind")) {
        status = lex_word(line, "kind", NULL, 15, kind);
        if (status != ST_OK) return status;
        for (int i = 0; kind[i] != '\0'; i++) kind[i] = (char)tolower((unsigned char)kind[i]);
    }
    if (kind[0] != '\0' && strcmp(kind, "note") != 0 && strcmp(kind, "highlight") != 0) return ST_ARG;
    status = lex_word(line, "sort", "id", 15, sort);
    if (status != ST_OK) return status;
    status = lex_word(line, "order", "asc", 15, order);
    if (status != ST_OK) return status;
    if (strcmp(sort, "id") != 0 && strcmp(sort, "chapter") != 0 &&
        strcmp(sort, "chars") != 0 && strcmp(sort, "weight") != 0) return ST_ARG;
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) return ST_ARG;
    const char *limit_text = lex_get(line, "limit");
    if (limit_text == NULL) limit_text = "100";
    int64_t limit = 0;
    status = lex_int(limit_text, &limit);
    if (status != ST_OK) return status;
    status = lex_within(limit, 1, 100);
    if (status != ST_OK) return status;
    int64_t low = 0;
    int64_t high = 5000;
    const char *text = lex_get(line, "chapter_min");
    if (text != NULL) {
        status = lex_int(text, &low);
        if (status != ST_OK) return status;
    }
    text = lex_get(line, "chapter_max");
    if (text != NULL) {
        status = lex_int(text, &high);
        if (status != ST_OK) return status;
    }
    if (low < 0 || high < 0 || low > high) return ST_RANGE;
    if (lex_has(line, "q")) {
        status = lex_word(line, "q", NULL, 64, query);
        if (status != ST_OK) return status;
        for (int i = 0; query[i] != '\0'; i++) query[i] = (char)tolower((unsigned char)query[i]);
    }
    char book_filter[ID_CAP] = "";
    if (lex_has(line, "book")) {
        status = lex_id(lex_get(line, "book"), 'B', book_filter);
        if (status != ST_OK) return status;
        if (reg_find_book((Registry *)registry, book_filter) == NULL) return ST_NOT_FOUND;
    }
    const Note *matches[MAX_NOTES];
    int count = 0;
    for (int i = 0; i < registry->note_count; i++) {
        const Note *note = &registry->notes[i];
        if (book_filter[0] != '\0' && strcmp(note->book, book_filter) != 0) continue;
        if (kind[0] != '\0' && strcmp(note->kind, kind) != 0) continue;
        if (low != 0 && note->chapter < low) continue;
        if (note->chapter > high) continue;
        if (query[0] != '\0') {
            char lowered[TEXT_CAP];
            snprintf(lowered, sizeof(lowered), "%s", note->text);
            for (int j = 0; lowered[j] != '\0'; j++) lowered[j] = (char)tolower((unsigned char)lowered[j]);
            if (strstr(lowered, query) == NULL) continue;
        }
        matches[count++] = note;
    }
    int field = strcmp(sort, "id") == 0 ? 0 : (strcmp(sort, "chapter") == 0 ? 1 :
                (strcmp(sort, "chars") == 0 ? 2 : 3));
    sort_matches(matches, count, field, strcmp(order, "desc") == 0);
    int shown = count < (int)limit ? count : (int)limit;
    char text_line[OUT_LINE_CAP];
    snprintf(text_line, sizeof(text_line), "SEARCH count=%d shown=%d", count, shown);
    out_add(out, text_line);
    for (int i = 0; i < shown; i++) {
        const Note *note = matches[i];
        snprintf(text_line, sizeof(text_line),
                 "SNOTE id=%s book=%s chapter=%" PRId64 " kind=%s chars=%" PRId64 " weight=%" PRId64,
                 note->id, note->book, note->chapter, note->kind, dom_chars(note), note->weight);
        out_add(out, text_line);
    }
    return ST_OK;
}
