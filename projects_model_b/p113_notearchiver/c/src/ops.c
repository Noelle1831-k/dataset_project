#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "book", "title", "words", "tags"};
static const char *const UPDATE_KEYS[] = {"id", "book", "title", "words", "tags", "tag"};
static const char *const TRANSITION_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"n"};

static StatusCode check_keys(const Request *request, const char *const keys[], int count) {
    for (int i = 0; i < request->count; ++i) {
        bool allowed = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(request->keys[i], keys[j]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return ST_BAD_KEY;
        }
    }
    return ST_OK;
}

static bool read_ident(const Request *request, const char *key, char *out, size_t cap) {
    const char *value = lex_find(request, key);
    if (value == NULL || !lex_valid_ident(value)) {
        return false;
    }
    snprintf(out, cap, "%s", value);
    return true;
}

static bool read_int(const Request *request, const char *key, int64_t low,
                     int64_t high, int64_t *out) {
    const char *value = lex_find(request, key);
    if (value == NULL) {
        return false;
    }
    return lex_decode_int(value, low, high, out);
}

StatusCode ops_register(Registry *reg, Journal *journal, const Request *request,
                        char *out, size_t cap) {
    StatusCode status = check_keys(request, REGISTER_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    char nid[NA_MAX_IDENT + 1];
    char book[NA_MAX_IDENT + 1];
    char title[NA_MAX_IDENT + 1];
    int64_t words = 0;
    const bool ok = read_ident(request, "id", nid, sizeof(nid))
                    && read_ident(request, "book", book, sizeof(book))
                    && read_ident(request, "title", title, sizeof(title))
                    && read_int(request, "words", 0, NA_MAX_WORDS, &words);
    if (!ok) {
        return ST_BAD_ARG;
    }
    char tags[NA_MAX_TAGS][NA_TAG_LEN + 1];
    int tag_count = 0;
    if (lex_has(request, "tags")
        && !lex_decode_tags(lex_find(request, "tags"), tags, &tag_count)) {
        return ST_BAD_ARG;
    }
    if (reg_has(reg, nid)) {
        return ST_DUPLICATE;
    }
    Note note;
    dom_build(&note, nid, book, title, words, (const char (*)[NA_TAG_LEN + 1])tags, tag_count);
    reg_add(reg, &note);
    jrn_record(journal, NULL, &note);
    snprintf(out, cap, "OK REGISTER id=%s rev=%" PRId64, nid, note.rev);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const Request *request,
                      char *out, size_t cap) {
    StatusCode status = check_keys(request, UPDATE_KEYS, 6);
    if (status != ST_OK) {
        return status;
    }
    char nid[NA_MAX_IDENT + 1];
    if (!read_ident(request, "id", nid, sizeof(nid))) {
        return ST_BAD_ARG;
    }
    Note *note = reg_get(reg, nid);
    if (note == NULL) {
        return ST_NOT_FOUND;
    }
    int fields = 0;
    for (int i = 0; i < request->count; ++i) {
        if (strcmp(request->keys[i], "id") != 0) {
            fields += 1;
        }
    }
    if (fields == 0) {
        return ST_BAD_ARG;
    }
    char book[NA_MAX_IDENT + 1];
    char title[NA_MAX_IDENT + 1];
    snprintf(book, sizeof(book), "%s", note->book);
    snprintf(title, sizeof(title), "%s", note->title);
    if (lex_has(request, "book") && !read_ident(request, "book", book, sizeof(book))) {
        return ST_BAD_ARG;
    }
    if (lex_has(request, "title") && !read_ident(request, "title", title, sizeof(title))) {
        return ST_BAD_ARG;
    }
    int64_t words = note->words;
    if (lex_has(request, "words") && !read_int(request, "words", 0, NA_MAX_WORDS, &words)) {
        return ST_BAD_ARG;
    }
    char tags[NA_MAX_TAGS][NA_TAG_LEN + 1];
    memcpy(tags, note->tags, sizeof(tags));
    int tag_count = note->tag_count;
    if (lex_has(request, "tags")
        && !lex_decode_tags(lex_find(request, "tags"), tags, &tag_count)) {
        return ST_BAD_ARG;
    }
    if (lex_has(request, "tag")) {
        char extra[NA_MAX_TAGS][NA_TAG_LEN + 1];
        int extra_count = 0;
        if (!lex_decode_tags(lex_find(request, "tag"), extra, &extra_count)) {
            return ST_BAD_ARG;
        }
        int total = tag_count;
        for (int i = 0; i < extra_count; ++i) {
            bool present = false;
            for (int j = 0; j < tag_count; ++j) {
                if (strcmp(tags[j], extra[i]) == 0) {
                    present = true;
                    break;
                }
            }
            if (!present) {
                if (total < NA_MAX_TAGS) {
                    snprintf(tags[total], NA_TAG_LEN + 1, "%s", extra[i]);
                }
                total += 1;
            }
        }
        if (total > NA_MAX_TAGS) {
            return ST_BAD_ARG;
        }
        tag_count = total;
    }
    Note before;
    dom_clone(&before, note);
    snprintf(note->book, sizeof(note->book), "%s", book);
    snprintf(note->title, sizeof(note->title), "%s", title);
    note->words = words;
    memcpy(note->tags, tags, sizeof(note->tags));
    note->tag_count = tag_count;
    note->rev += 1;
    jrn_record(journal, &before, note);
    snprintf(out, cap, "OK UPDATE id=%s rev=%" PRId64, nid, note->rev);
    return ST_OK;
}

static StatusCode transition(Registry *reg, Journal *journal, const Request *request,
                             const char *target, const char *verb, char *out, size_t cap) {
    StatusCode status = check_keys(request, TRANSITION_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    char nid[NA_MAX_IDENT + 1];
    if (!read_ident(request, "id", nid, sizeof(nid))) {
        return ST_BAD_ARG;
    }
    Note *note = reg_get(reg, nid);
    if (note == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(note->status, target) == 0) {
        return ST_BAD_STATE;
    }
    Note before;
    dom_clone(&before, note);
    snprintf(note->status, sizeof(note->status), "%s", target);
    note->rev += 1;
    jrn_record(journal, &before, note);
    snprintf(out, cap, "OK %s id=%s status=%s rev=%" PRId64, verb, nid, target, note->rev);
    return ST_OK;
}

StatusCode ops_archive(Registry *reg, Journal *journal, const Request *request,
                       char *out, size_t cap) {
    return transition(reg, journal, request, "ARCHIVED", "ARCHIVE", out, cap);
}

StatusCode ops_restore(Registry *reg, Journal *journal, const Request *request,
                       char *out, size_t cap) {
    return transition(reg, journal, request, "ACTIVE", "RESTORE", out, cap);
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Request *request,
                        char *out, size_t cap) {
    StatusCode status = check_keys(request, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t count = 0;
    if (!read_int(request, "n", 1, NA_MUTATION_LIMIT, &count)) {
        return ST_BAD_ARG;
    }
    const int undone = jrn_undo(journal, (int)count, reg);
    if (undone == 0) {
        return ST_EMPTY;
    }
    snprintf(out, cap, "OK ROLLBACK undone=%d live=%d", undone, reg_size(reg));
    return ST_OK;
}
