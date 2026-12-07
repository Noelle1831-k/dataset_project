#include "common.h"

static const char *const FILTER_KEYS[] = {"mode", "book", "kind", "tag", "minwords", "maxwords", "sort", "limit"};
static const char *const TOP_KEYS[] = {"mode", "book", "kind", "limit"};
static const char *const QUERY_KINDS[] = {"*", "text", "image", "diagram"};

StatusCode srch_selector(const Parsed *parsed, const char *key, const char *fallback, const char **value) {
    const char *raw = lex_get(parsed, key);
    if (raw == NULL) raw = fallback;
    if (raw == NULL) return ST_BAD_ARG;
    if (strcmp(raw, "*") != 0 && !dom_is_word(raw, 24)) return ST_BAD_ARG;
    *value = raw;
    return ST_OK;
}

void srch_scan(Registry *reg, const char *book, const char *kind, const char *tag,
               int64_t minimum, int64_t maximum, NoteList *list) {
    list->count = 0;
    for (int i = 0; i < reg->note_count; ++i) {
        Note *note = &reg->notes[i];
        if (strcmp(book, "*") != 0 && strcmp(note->book, book) != 0) continue;
        if (strcmp(kind, "*") != 0 && strcmp(note->kind, kind) != 0) continue;
        if (strcmp(tag, "*") != 0) {
            bool found = false;
            for (int j = 0; j < note->tag_count; ++j) found |= strcmp(note->tags[j], tag) == 0;
            if (!found) continue;
        }
        if (note->words < minimum || note->words > maximum) continue;
        list->rows[list->count++] = note;
    }
}

static int compare_notes(const Note *left, const Note *right, const char *sort_key) {
    if (strcmp(sort_key, "words_asc") == 0 && left->words != right->words) return left->words < right->words ? -1 : 1;
    if (strcmp(sort_key, "words_desc") == 0 && left->words != right->words) return left->words > right->words ? -1 : 1;
    if (strcmp(sort_key, "score_desc") == 0) {
        int64_t a = dom_score(left), b = dom_score(right);
        if (a != b) return a > b ? -1 : 1;
    }
    return strcmp(left->nid, right->nid);
}

void srch_order(NoteList *list, const char *sort_key) {
    for (int i = 1; i < list->count; ++i) {
        const Note *key = list->rows[i];
        int j = i - 1;
        while (j >= 0 && compare_notes(key, list->rows[j], sort_key) < 0) {
            list->rows[j + 1] = list->rows[j];
            j--;
        }
        list->rows[j + 1] = key;
    }
}

StatusCode srch_filter(Registry *reg, const Parsed *args) {
    StatusCode status = lex_allow(args, FILTER_KEYS, 8);
    if (status != ST_OK) return status;
    const char *book = NULL, *kind = NULL, *tag = NULL, *sort_key = NULL;
    if ((status = srch_selector(args, "book", "*", &book)) != ST_OK ||
        (status = lex_enum(args, "kind", QUERY_KINDS, 4, "*", &kind)) != ST_OK ||
        (status = srch_selector(args, "tag", "*", &tag)) != ST_OK) return status;
    int64_t minimum = 0, maximum = 0, limit = 0;
    if ((status = lex_int(args, "minwords", &(int64_t){0}, 0, MAX_WORDS, &minimum)) != ST_OK ||
        (status = lex_int(args, "maxwords", &(int64_t){MAX_WORDS}, 0, MAX_WORDS, &maximum)) != ST_OK ||
        (status = lex_int(args, "limit", &(int64_t){10}, 0, 1000, &limit)) != ST_OK) return status;
    if (minimum > maximum) return ST_RANGE;
    if ((status = lex_enum(args, "sort", DOM_SORTS, 4, "nid_asc", &sort_key)) != ST_OK) return status;
    if (strcmp(book, "*") != 0 && reg_find_book(reg, book) == NULL) return ST_NOT_FOUND;
    NoteList list;
    srch_scan(reg, book, kind, tag, minimum, maximum, &list);
    srch_order(&list, sort_key);
    int shown = list.count < (int)limit ? list.count : (int)limit;
    printf("RESULT mode=filter count=%d total=%d\n", shown, list.count);
    for (int i = 0; i < shown; ++i) met_print_note(list.rows[i]);
    return ST_OK;
}

StatusCode srch_top(Registry *reg, const Parsed *args) {
    StatusCode status = lex_allow(args, TOP_KEYS, 4);
    if (status != ST_OK) return status;
    const char *book = NULL, *kind = NULL;
    int64_t limit = 0;
    if ((status = srch_selector(args, "book", "*", &book)) != ST_OK ||
        (status = lex_enum(args, "kind", QUERY_KINDS, 4, "*", &kind)) != ST_OK ||
        (status = lex_int(args, "limit", &(int64_t){5}, 0, 1000, &limit)) != ST_OK) return status;
    if (strcmp(book, "*") != 0 && reg_find_book(reg, book) == NULL) return ST_NOT_FOUND;
    NoteList list;
    srch_scan(reg, book, kind, "*", 0, MAX_WORDS, &list);
    srch_order(&list, "score_desc");
    int shown = list.count < (int)limit ? list.count : (int)limit;
    printf("RESULT mode=top count=%d total=%d\n", shown, list.count);
    for (int i = 0; i < shown; ++i) met_print_rank(i + 1, list.rows[i]);
    return ST_OK;
}
