#include "common.h"

const char *const DOM_KINDS[3] = {"text", "image", "diagram"};
const char *const DOM_SORTS[4] = {"nid_asc", "words_asc", "words_desc", "score_desc"};

bool dom_is_word(const char *value, size_t limit) {
    size_t length = strlen(value);
    if (length == 0 || length > limit || !isalpha((unsigned char)value[0]) || value[0] > 127) return false;
    for (size_t i = 0; i < length; ++i) {
        if (value[i] > 127 ||
            (!isalnum((unsigned char)value[i]) && value[i] != '_' && value[i] != '-')) return false;
    }
    return true;
}

StatusCode dom_make_book(const char *book, const char *subject, const char *title, Book *out) {
    if (!dom_is_word(book, 16) || !dom_is_word(subject, 24) || !dom_is_word(title, 24)) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    snprintf(out->book, ID_SIZE, "%s", book);
    snprintf(out->subject, LABEL_SIZE, "%s", subject);
    snprintf(out->title, LABEL_SIZE, "%s", title);
    return ST_OK;
}

StatusCode dom_make_note(const char *nid, const char *book, const char *kind, int64_t words,
                         const char tags[MAX_TAGS][TAG_SIZE], int tag_count,
                         int bookmark, int highlight, Note *out) {
    bool valid_kind = false;
    for (int i = 0; i < 3; ++i) valid_kind |= strcmp(kind, DOM_KINDS[i]) == 0;
    if (!dom_is_word(nid, 16) || !valid_kind || words < 0 || words > MAX_WORDS ||
        tag_count < 0 || tag_count > MAX_TAGS || bookmark < 0 || bookmark > 1 ||
        highlight < 0 || highlight > 1) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    snprintf(out->nid, ID_SIZE, "%s", nid);
    snprintf(out->book, ID_SIZE, "%s", book);
    snprintf(out->kind, sizeof(out->kind), "%s", kind);
    out->words = words;
    out->tag_count = tag_count;
    out->bookmark = bookmark;
    out->highlight = highlight;
    for (int i = 0; i < tag_count; ++i) snprintf(out->tags[i], TAG_SIZE, "%s", tags[i]);
    return ST_OK;
}

StatusCode dom_parse_tags(const char *raw, char tags[MAX_TAGS][TAG_SIZE], int *count) {
    char work[ARG_VALUE_SIZE];
    *count = 0;
    if (strcmp(raw, "-") == 0) return ST_OK;
    snprintf(work, sizeof(work), "%s", raw);
    char *start = work;
    while (true) {
        char *comma = strchr(start, ',');
        if (comma != NULL) *comma = '\0';
        if (!dom_is_word(start, 12) || *count >= MAX_TAGS) return ST_BAD_ARG;
        for (int i = 0; i < *count; ++i) if (strcmp(tags[i], start) == 0) return ST_BAD_ARG;
        snprintf(tags[*count], TAG_SIZE, "%s", start);
        (*count)++;
        if (comma == NULL) break;
        start = comma + 1;
    }
    return ST_OK;
}

int64_t dom_score(const Note *note) {
    int64_t bonus = strcmp(note->kind, "text") == 0 ? 5 : (strcmp(note->kind, "image") == 0 ? 3 : 1);
    return note->words * 10 + note->bookmark * 40 + note->highlight * 25 + bonus;
}

void dom_format_tags(const Note *note, char *out, size_t size) {
    if (note->tag_count == 0) { snprintf(out, size, "-"); return; }
    size_t used = 0;
    out[0] = '\0';
    for (int i = 0; i < note->tag_count; ++i) {
        used += (size_t)snprintf(out + used, size - used, "%s%s", i ? "," : "", note->tags[i]);
        if (used >= size) break;
    }
}
