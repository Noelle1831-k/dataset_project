#include "common.h"

static void lower_copy(const char *source, char *target) {
    size_t index = 0;
    for (; source[index] != '\0' && index < TOKEN_LEN - 1; index++) {
        target[index] = (char)tolower((unsigned char)source[index]);
    }
    target[index] = '\0';
}

static int id_cmp(const void *left, const void *right) {
    return strcmp(((const Record *)left)->id, ((const Record *)right)->id);
}

static int primary_cmp(const Record *left, const Record *right, const char *key, int descending) {
    int result = 0;
    if (strcmp(key, "size") == 0) result = (left->size > right->size) - (left->size < right->size);
    else if (strcmp(key, "priority") == 0) result = (left->priority > right->priority) - (left->priority < right->priority);
    else if (strcmp(key, "score") == 0) result = (left->score > right->score) - (left->score < right->score);
    else {
        const char *a = strcmp(key, "kind") == 0 ? left->kind : strcmp(key, "src") == 0 ? left->src :
                        strcmp(key, "dst") == 0 ? left->dst : strcmp(key, "status") == 0 ? left->status : left->id;
        const char *b = strcmp(key, "kind") == 0 ? right->kind : strcmp(key, "src") == 0 ? right->src :
                        strcmp(key, "dst") == 0 ? right->dst : strcmp(key, "status") == 0 ? right->status : right->id;
        result = strcmp(a, b);
    }
    return descending ? -result : result;
}

static int matches(const Record *record, const Query *query) {
    if (query->has_kind && strcmp(record->kind, query->kind) != 0) return 0;
    if (query->has_src && strcmp(record->src, query->src) != 0) return 0;
    if (query->has_dst && strcmp(record->dst, query->dst) != 0) return 0;
    if (query->has_status && strcmp(record->status, query->status) != 0) return 0;
    if (query->has_min_size && record->size < query->min_size) return 0;
    if (query->has_max_size && record->size > query->max_size) return 0;
    if (query->has_min_score && record->score < query->min_score) return 0;
    return 1;
}

static StatusCode parse_query(char tokens[][TOKEN_LEN], int count, Query *query) {
    static const char *KINDS[] = {"doc", "sheet", "slide", "image"};
    static const char *STATUSES[] = {"queued", "converted", "failed"};
    static const char *SORTS[] = {"id", "kind", "src", "dst", "size", "priority", "status", "score"};
    static const char *ORDERS[] = {"asc", "desc"};
    memset(query, 0, sizeof(Query));
    strcpy(query->sort_key, "id");
    strcpy(query->order, "asc");
    query->top = 100;
    for (int index = 0; index < count; index++) {
        char key[TOKEN_LEN], value[TOKEN_LEN], decoded[TOKEN_LEN];
        if (!lex_split(tokens[index], key, value)) return ST_BAD_SYNTAX;
        if (strcmp(key, "kind") == 0) {
            if (!lex_word(value, KINDS, 4, decoded)) return ST_BAD_VALUE;
            query->has_kind = 1; strcpy(query->kind, decoded);
        } else if (strcmp(key, "src") == 0 || strcmp(key, "dst") == 0) {
            lower_copy(value, decoded);
            if (!dom_all_fmt_ok(decoded)) return ST_BAD_VALUE;
            if (key[0] == 's') { query->has_src = 1; strcpy(query->src, decoded); }
            else { query->has_dst = 1; strcpy(query->dst, decoded); }
        } else if (strcmp(key, "status") == 0) {
            if (!lex_word(value, STATUSES, 3, decoded)) return ST_BAD_VALUE;
            query->has_status = 1; strcpy(query->status, decoded);
        } else if (strcmp(key, "min_size") == 0 || strcmp(key, "max_size") == 0) {
            int64_t number = 0;
            if (!lex_int(value, 0, 1000000, &number)) return ST_BAD_VALUE;
            if (strcmp(key, "min_size") == 0) { query->has_min_size = 1; query->min_size = number; }
            else { query->has_max_size = 1; query->max_size = number; }
        } else if (strcmp(key, "min_score") == 0) {
            if (!lex_int(value, 0, 1000, &query->min_score)) return ST_BAD_VALUE;
            query->has_min_score = 1;
        } else if (strcmp(key, "sort") == 0) {
            if (!lex_word(value, SORTS, 8, query->sort_key)) return ST_BAD_VALUE;
        } else if (strcmp(key, "order") == 0) {
            if (!lex_word(value, ORDERS, 2, query->order)) return ST_BAD_VALUE;
        } else if (strcmp(key, "top") == 0) {
            if (!lex_int(value, 0, 100, &query->top)) return ST_BAD_VALUE;
        } else return ST_BAD_FIELD;
    }
    return ST_OK;
}

StatusCode srch_run(const Registry *registry, char tokens[][TOKEN_LEN], int count,
                    Record *selected, int *selected_count) {
    Query query;
    StatusCode code = parse_query(tokens, count, &query);
    if (code != ST_OK) return code;
    Record chosen[MAX_RECORDS];
    int total = reg_sorted(registry, chosen);
    int filtered = 0;
    for (int index = 0; index < total; index++) {
        if (matches(&chosen[index], &query)) chosen[filtered++] = chosen[index];
    }
    qsort(chosen, (size_t)filtered, sizeof(Record), id_cmp);
    int descending = strcmp(query.order, "desc") == 0;
    for (int index = 1; index < filtered; index++) {
        Record value = chosen[index];
        int cursor = index;
        while (cursor > 0 && primary_cmp(&chosen[cursor - 1], &value, query.sort_key, descending) > 0) {
            chosen[cursor] = chosen[cursor - 1];
            cursor--;
        }
        chosen[cursor] = value;
    }
    if (query.top < filtered) filtered = (int)query.top;
    for (int index = 0; index < filtered; index++) selected[index] = chosen[index];
    *selected_count = filtered;
    return ST_OK;
}
