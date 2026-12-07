#include "common.h"

static void copy_text(char *dst, size_t cap, const char *src) {
    if (src == NULL) {
        src = "";
    }
    snprintf(dst, cap, "%s", src);
}

void dom_build(Note *note, const char *nid, const char *book, const char *title,
               int64_t words, const char (*tags)[NA_TAG_LEN + 1], int tag_count) {
    memset(note, 0, sizeof(*note));
    copy_text(note->nid, sizeof(note->nid), nid);
    copy_text(note->book, sizeof(note->book), book);
    copy_text(note->title, sizeof(note->title), title);
    note->words = words;
    copy_text(note->status, sizeof(note->status), "ACTIVE");
    note->tag_count = tag_count;
    for (int i = 0; i < tag_count; ++i) {
        copy_text(note->tags[i], NA_TAG_LEN + 1, tags[i]);
    }
    note->rev = 1;
}

void dom_clone(Note *dst, const Note *src) {
    *dst = *src;
}

void dom_tag_text(const Note *note, char *out, size_t cap) {
    if (note->tag_count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    size_t used = 0;
    out[0] = '\0';
    for (int i = 0; i < note->tag_count; ++i) {
        const int written = snprintf(out + used, cap - used, "%s%s",
                                     i == 0 ? "" : ",", note->tags[i]);
        if (written < 0 || (size_t)written >= cap - used) {
            break;
        }
        used += (size_t)written;
    }
}

void dom_note_line(const Note *note, char *out, size_t cap) {
    char tags[NA_MAX_VALUE];
    dom_tag_text(note, tags, sizeof(tags));
    snprintf(out, cap,
             "NOTE id=%s book=%s title=%s words=%" PRId64 " status=%s tags=%s rev=%" PRId64,
             note->nid, note->book, note->title, note->words,
             note->status, tags, note->rev);
}

bool dom_status_of(const char *text, char *out) {
    if (text == NULL || strlen(text) >= 16) {
        return false;
    }
    size_t i = 0;
    for (; text[i] != '\0'; ++i) {
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[i] = '\0';
    return strcmp(out, "ACTIVE") == 0 || strcmp(out, "ARCHIVED") == 0;
}
