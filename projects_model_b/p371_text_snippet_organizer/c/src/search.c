#include "common.h"

enum SearchField { FIELD_SCORE = 0, FIELD_ID, FIELD_TITLE, FIELD_LEN };

static int compare_snippets(const Snippet *left, const Snippet *right,
                            int field, int descending) {
    int primary = 0;
    if (field == FIELD_SCORE) {
        if (left->score != right->score) {
            primary = left->score < right->score ? -1 : 1;
        }
    } else if (field == FIELD_LEN) {
        size_t a = strlen(left->body);
        size_t b = strlen(right->body);
        if (a != b) {
            primary = a < b ? -1 : 1;
        }
    } else if (field == FIELD_TITLE) {
        primary = strcmp(left->title, right->title);
    } else {
        primary = strcmp(left->id, right->id);
    }
    if (primary != 0) {
        return descending ? -primary : primary;
    }
    return strcmp(left->id, right->id);
}

static void insertion_sort(Snippet *rows, int count, int field, int descending) {
    for (int index = 1; index < count; ++index) {
        Snippet key = rows[index];
        int cursor = index - 1;
        while (cursor >= 0 &&
               compare_snippets(&rows[cursor], &key, field, descending) > 0) {
            rows[cursor + 1] = rows[cursor];
            cursor -= 1;
        }
        rows[cursor + 1] = key;
    }
}

static void lower_copy(char *out, const char *value, size_t size) {
    size_t index = 0;
    while (value[index] != '\0' && index + 1 < size) {
        out[index] = (char)tolower((unsigned char)value[index]);
        index += 1;
    }
    out[index] = '\0';
}

StatusCode srch_run(const Registry *registry, const ParsedLine *line, Output *out) {
    const char *optional[] = {"tag", "term", "min_len", "max_len", "sort",
                              "order", "limit"};
    StatusCode status = lex_require(line, NULL, 0, optional, 7);
    if (status != ST_OK) {
        return status;
    }
    int64_t min_len = 0;
    int64_t max_len = 0;
    int64_t limit = 0;
    status = lex_parse_int(line, "min_len", 0, 0, 1000, &min_len);
    if (status == ST_OK) {
        status = lex_parse_int(line, "max_len", 1000, 0, 1000, &max_len);
    }
    if (status == ST_OK) {
        status = lex_parse_int(line, "limit", 20, 0, 100, &limit);
    }
    if (status != ST_OK) {
        return status;
    }
    if (min_len > max_len) {
        return ST_ARG;
    }
    char sort[16];
    char order[16];
    sort[0] = '\0';
    order[0] = '\0';
    if (lex_has(line, "sort")) {
        const char *raw = lex_value(line, "sort");
        if (strlen(raw) >= sizeof(sort)) {
            return ST_ARG;
        }
        lower_copy(sort, raw, sizeof(sort));
    }
    if (lex_has(line, "order")) {
        const char *raw = lex_value(line, "order");
        if (strlen(raw) >= sizeof(order)) {
            return ST_ARG;
        }
        lower_copy(order, raw, sizeof(order));
    }
    int field = FIELD_SCORE;
    int descending = 1;
    if (sort[0] != '\0') {
        if (strcmp(sort, "score") == 0) {
            field = FIELD_SCORE;
        } else if (strcmp(sort, "id") == 0) {
            field = FIELD_ID;
        } else if (strcmp(sort, "title") == 0) {
            field = FIELD_TITLE;
        } else if (strcmp(sort, "len") == 0) {
            field = FIELD_LEN;
        } else {
            return ST_ARG;
        }
    }
    if (order[0] != '\0') {
        if (strcmp(order, "asc") == 0) {
            descending = 0;
        } else if (strcmp(order, "desc") == 0) {
            descending = 1;
        } else {
            return ST_ARG;
        }
    }
    char tag[MAX_TAG_LEN + 1];
    bool use_tag = false;
    if (lex_has(line, "tag")) {
        char tags[MAX_TAGS][MAX_TAG_LEN + 1];
        int tag_count = 0;
        status = dom_normalize_tags(lex_value(line, "tag"), tags, &tag_count);
        if (status != ST_OK || tag_count != 1) {
            return ST_ARG;
        }
        strcpy(tag, tags[0]);
        use_tag = true;
    }
    char term[25];
    term[0] = '\0';
    if (lex_has(line, "term")) {
        const char *raw = lex_value(line, "term");
        if (strlen(raw) > 24) {
            return ST_ARG;
        }
        lower_copy(term, raw, sizeof(term));
    }
    Snippet rows[MAX_RECORDS];
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Snippet *item = &registry->items[index];
        int64_t length = (int64_t)strlen(item->body);
        if (length < min_len || length > max_len) {
            continue;
        }
        if (use_tag) {
            bool found = false;
            for (int tag_index = 0; tag_index < item->tag_count; ++tag_index) {
                if (strcmp(item->tags[tag_index], tag) == 0) {
                    found = true;
                }
            }
            if (!found) {
                continue;
            }
        }
        if (term[0] != '\0') {
            char haystack[MAX_TITLE + MAX_BODY + MAX_DESC + 3];
            snprintf(haystack, sizeof(haystack), "%s %s %s", item->title,
                     item->body, item->desc);
            char lowered[MAX_TITLE + MAX_BODY + MAX_DESC + 3];
            lower_copy(lowered, haystack, sizeof(lowered));
            if (strstr(lowered, term) == NULL) {
                continue;
            }
        }
        rows[count] = *item;
        count += 1;
    }
    insertion_sort(rows, count, field, descending);
    int chosen = count;
    if (limit < chosen) {
        chosen = (int)limit;
    }
    out_add(out, "RESULT %d", chosen);
    for (int index = 0; index < chosen; ++index) {
        char tags_text[(MAX_TAGS * (MAX_TAG_LEN + 1)) + 1];
        dom_tags_text(&rows[index], tags_text);
        out_add(out, "ITEM %s|%" PRId64 "|%zu|%s|%s", rows[index].id,
                rows[index].score, strlen(rows[index].body), tags_text,
                rows[index].title);
    }
    return ST_OK;
}
