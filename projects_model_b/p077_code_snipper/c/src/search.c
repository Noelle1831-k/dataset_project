#include "common.h"

static SortKind compare_sort = SORT_QUALITY;
static bool compare_descending = true;

static bool tag_is_valid(const char *tag) {
    if (tag == NULL || !*tag || strlen(tag) >= TAG_NAME_CAP) {
        return false;
    }
    for (const char *cursor = tag; *cursor; ++cursor) {
        const unsigned char ch = (unsigned char)*cursor;
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

StatusCode srch_parse_filter(const Fields *fields, FilterQuery *query) {
    static const char *const allowed[] = {
        "lang", "tag", "min_quality", "max_lines", "sort", "order", "limit"
    };
    StatusCode status = lex_reject_unknown(fields, allowed, 7);
    if (status != ST_OK) {
        return status;
    }
    memset(query, 0, sizeof(*query));
    query->min_quality = 0;
    query->max_lines = MAX_LINES;
    query->sort = SORT_QUALITY;
    query->descending = true;
    query->limit = -1;
    if (lex_has(fields, "lang")) {
        status = dom_validate_lang(lex_get(fields, "lang"), query->lang, sizeof(query->lang));
        if (status != ST_OK) {
            return status;
        }
        query->has_lang = true;
    }
    if (lex_has(fields, "tag")) {
        const char *tag = lex_get(fields, "tag");
        if (!tag_is_valid(tag)) {
            return ST_BAD_TAGS;
        }
        memcpy(query->tag, tag, strlen(tag) + 1);
        query->has_tag = true;
    }
    if (lex_has(fields, "min_quality")) {
        status = lex_must_int(fields, "min_quality", 0, 100, &query->min_quality);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "max_lines")) {
        status = lex_must_int(fields, "max_lines", 0, MAX_LINES, &query->max_lines);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "sort")) {
        const char *sort = lex_get(fields, "sort");
        if (strcmp(sort, "quality") == 0) query->sort = SORT_QUALITY;
        else if (strcmp(sort, "lines") == 0) query->sort = SORT_LINES;
        else if (strcmp(sort, "id") == 0) query->sort = SORT_ID;
        else if (strcmp(sort, "title") == 0) query->sort = SORT_TITLE;
        else return ST_BAD_ARG;
    }
    if (lex_has(fields, "order")) {
        const char *order = lex_get(fields, "order");
        if (strcmp(order, "asc") == 0) query->descending = false;
        else if (strcmp(order, "desc") == 0) query->descending = true;
        else return ST_BAD_ARG;
    }
    if (lex_has(fields, "limit")) {
        status = lex_must_int(fields, "limit", 0, 10000, &query->limit);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

static int compare_filter_rows(const void *left_ptr, const void *right_ptr) {
    const Snippet *left = left_ptr;
    const Snippet *right = right_ptr;
    int result = 0;
    if (compare_sort == SORT_TITLE) {
        result = strcmp(left->title, right->title);
    } else if (compare_sort == SORT_LINES) {
        result = left->lines < right->lines ? -1 : (left->lines > right->lines ? 1 : 0);
    } else if (compare_sort == SORT_ID) {
        result = left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
    } else {
        result = left->quality < right->quality ? -1 : (left->quality > right->quality ? 1 : 0);
    }
    if (result != 0) {
        return compare_descending ? -result : result;
    }
    return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
}

StatusCode srch_filter(const Registry *registry, const Fields *fields, Snippet *rows,
                       int capacity, int *total, int *shown) {
    FilterQuery query;
    StatusCode status = srch_parse_filter(fields, &query);
    if (status != ST_OK) {
        return status;
    }
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Snippet *snippet = &registry->items[index];
        if (query.has_lang && strcmp(snippet->lang, query.lang) != 0) continue;
        if (query.has_tag) {
            char tags[MAX_TAGS][TAG_NAME_CAP];
            const int tag_count = dom_split_tags(snippet->tags, tags, MAX_TAGS);
            bool found = false;
            for (int slot = 0; slot < tag_count; ++slot) {
                if (strcmp(tags[slot], query.tag) == 0) found = true;
            }
            if (!found) continue;
        }
        if (snippet->quality < query.min_quality) continue;
        if (snippet->lines > query.max_lines) continue;
        if (count < capacity) memcpy(&rows[count], snippet, sizeof(Snippet));
        ++count;
    }
    *total = count;
    compare_sort = query.sort;
    compare_descending = query.descending;
    qsort(rows, (size_t)(count < capacity ? count : capacity), sizeof(Snippet), compare_filter_rows);
    int visible = count < capacity ? count : capacity;
    if (query.limit >= 0 && query.limit < visible) visible = (int)query.limit;
    *shown = visible;
    return ST_OK;
}

static int compare_rank_rows(const void *left_ptr, const void *right_ptr) {
    const Snippet *left = left_ptr;
    const Snippet *right = right_ptr;
    if (left->quality != right->quality) return left->quality > right->quality ? -1 : 1;
    if (left->lines != right->lines) return left->lines > right->lines ? -1 : 1;
    return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
}

StatusCode srch_leaderboard(const Registry *registry, const Fields *fields, Snippet *rows,
                            int capacity, int *total, int *shown) {
    static const char *const allowed[] = {"lang", "limit"};
    StatusCode status = lex_reject_unknown(fields, allowed, 2);
    if (status != ST_OK) {
        return status;
    }
    bool has_lang = false;
    char lang[LANG_CAP];
    if (lex_has(fields, "lang") && strcmp(lex_get(fields, "lang"), "*") != 0) {
        status = dom_validate_lang(lex_get(fields, "lang"), lang, sizeof(lang));
        if (status != ST_OK) {
            return status;
        }
        has_lang = true;
    }
    int64_t limit = 5;
    if (lex_has(fields, "limit")) {
        status = lex_must_int(fields, "limit", 0, 10000, &limit);
        if (status != ST_OK) {
            return status;
        }
    }
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Snippet *snippet = &registry->items[index];
        if (has_lang && strcmp(snippet->lang, lang) != 0) continue;
        if (count < capacity) memcpy(&rows[count], snippet, sizeof(Snippet));
        ++count;
    }
    *total = count;
    const int stored = count < capacity ? count : capacity;
    qsort(rows, (size_t)stored, sizeof(Snippet), compare_rank_rows);
    int visible = stored;
    if (limit < visible) visible = (int)limit;
    *shown = visible;
    return ST_OK;
}
