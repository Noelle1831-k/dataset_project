#include "common.h"

enum SortMode { SORT_ID = 0, SORT_TITLE, SORT_SCORE, SORT_REV };

static int srch_mode = SORT_SCORE;
static bool srch_descending = true;

static bool srch_matches(const Note *note, const LexRequest *request) {
    const LexField *field;
    field = lex_find(request, "lang");
    if (field != NULL && strcmp(field->value, note->lang) != 0) return false;
    field = lex_find(request, "status");
    if (field != NULL && strcmp(field->value, note->status) != 0) return false;
    field = lex_find(request, "topic");
    if (field != NULL && strcmp(field->value, note->topic) != 0) return false;
    field = lex_find(request, "tag");
    if (field != NULL && strcmp(field->value, note->tag) != 0) return false;
    return true;
}

static int srch_compare(const void *left, const void *right) {
    const Note *first = (const Note *)left;
    const Note *second = (const Note *)right;
    int comparison = 0;
    if (srch_mode == SORT_TITLE) {
        comparison = strcmp(first->title, second->title);
    } else if (srch_mode == SORT_SCORE) {
        if (first->score < second->score) comparison = -1;
        if (first->score > second->score) comparison = 1;
    } else if (srch_mode == SORT_REV) {
        if (first->rev < second->rev) comparison = -1;
        if (first->rev > second->rev) comparison = 1;
    } else {
        if (first->id < second->id) comparison = -1;
        if (first->id > second->id) comparison = 1;
    }
    if (comparison == 0) {
        return first->id < second->id ? -1 : first->id > second->id ? 1 : 0;
    }
    return srch_descending ? -comparison : comparison;
}

static bool srch_validate_texts(const LexRequest *request) {
    static const char *keys[] = {"lang", "status", "topic", "tag"};
    char scratch[NOTE_TEXT];
    int index;
    for (index = 0; index < 4; index++) {
        if (lex_find(request, keys[index]) != NULL
            && lex_text_field(request, keys[index], false, "", scratch) != ST_OK) {
            return false;
        }
    }
    return true;
}

StatusCode srch_filter(const Registry *registry, const LexRequest *request) {
    static const char *allowed[] = {
        "lang", "status", "topic", "tag", "min_score", "max_score",
        "sort", "order", "limit"};
    const Note *note;
    const LexField *field;
    Note *selected;
    int64_t low = 0;
    int64_t high = 100;
    int64_t limit = 100;
    int total = 0;
    int shown;
    int count;
    int index;
    StatusCode code;
    const char *sort_key = "score";
    const char *order = "desc";
    if (!lex_check_keys(request, allowed, 9)) return ST_BAD_ARG;
    if (!srch_validate_texts(request)) return ST_BAD_ARG;
    field = lex_find(request, "lang");
    if (field != NULL && !dom_is_lang(field->value)) return ST_BAD_ARG;
    field = lex_find(request, "status");
    if (field != NULL && !dom_is_status(field->value)) return ST_BAD_ARG;
    code = lex_int_field(request, "min_score", 0, 100, false, 0, &low);
    if (code != ST_OK) return code;
    code = lex_int_field(request, "max_score", 0, 100, false, 100, &high);
    if (code != ST_OK) return code;
    code = lex_int_field(request, "limit", 1, 100, false, 100, &limit);
    if (code != ST_OK) return code;
    if (low > high) return ST_RANGE;
    field = lex_find(request, "sort");
    if (field != NULL) sort_key = field->value;
    field = lex_find(request, "order");
    if (field != NULL) order = field->value;
    if (strcmp(sort_key, "id") == 0) srch_mode = SORT_ID;
    else if (strcmp(sort_key, "title") == 0) srch_mode = SORT_TITLE;
    else if (strcmp(sort_key, "score") == 0) srch_mode = SORT_SCORE;
    else if (strcmp(sort_key, "rev") == 0) srch_mode = SORT_REV;
    else return ST_BAD_ARG;
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    srch_descending = strcmp(order, "desc") == 0;
    count = registry->count;
    selected = (Note *)malloc((size_t)(count == 0 ? 1 : count) * sizeof(Note));
    if (selected == NULL) return ST_BAD_ARG;
    for (index = 0; index < registry->count; index++) {
        note = reg_at(registry, index);
        if (srch_matches(note, request) && low <= note->score
            && note->score <= high) {
            selected[total++] = *note;
        }
    }
    if (total > 1) qsort(selected, (size_t)total, sizeof(Note), srch_compare);
    shown = total < (int)limit ? total : (int)limit;
    printf("RESULT count=%d total=%d\n", shown, total);
    for (index = 0; index < shown; index++) {
        char line[NOTE_LINE];
        dom_note_line(&selected[index], line, sizeof(line));
        printf("%s\n", line);
    }
    free(selected);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const LexRequest *request) {
    static const char *allowed[] = {"n", "lang", "topic", "status"};
    static const char *text_keys[] = {"lang", "status", "topic"};
    Note *selected;
    char scratch[NOTE_TEXT];
    int64_t count = 5;
    int total = 0;
    int shown;
    int index;
    StatusCode code;
    const LexField *field;
    if (!lex_check_keys(request, allowed, 4)) return ST_BAD_ARG;
    code = lex_int_field(request, "n", 1, 20, false, 5, &count);
    if (code != ST_OK) return code;
    for (index = 0; index < 3; index++) {
        if (lex_find(request, text_keys[index]) != NULL
            && lex_text_field(request, text_keys[index], false, "", scratch) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    field = lex_find(request, "lang");
    if (field != NULL && !dom_is_lang(field->value)) return ST_BAD_ARG;
    field = lex_find(request, "status");
    if (field != NULL && !dom_is_status(field->value)) return ST_BAD_ARG;
    selected = (Note *)malloc((size_t)(registry->count == 0 ? 1 : registry->count)
                              * sizeof(Note));
    if (selected == NULL) return ST_BAD_ARG;
    for (index = 0; index < registry->count; index++) {
        const Note *note = reg_at(registry, index);
        if (srch_matches(note, request)) selected[total++] = *note;
    }
    srch_mode = SORT_SCORE;
    srch_descending = true;
    if (total > 1) qsort(selected, (size_t)total, sizeof(Note), srch_compare);
    shown = total < (int)count ? total : (int)count;
    for (index = 0; index < shown; index++) {
        printf("RANK pos=%d id=%" PRId64 " score=%d title=%s lang=%s\n",
               index + 1, selected[index].id, selected[index].score,
               selected[index].title, selected[index].lang);
    }
    printf("TOTAL n=%d\n", total);
    free(selected);
    return ST_OK;
}
