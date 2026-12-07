#include "common.h"

static bool dom_span_ok(const char *value, size_t len, size_t limit,
                        bool lower_only) {
    size_t i;
    if (len == 0 || len > limit) {
        return false;
    }
    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)value[i];
        bool alpha = lower_only ? (ch >= 'a' && ch <= 'z') : isalpha(ch) != 0;
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

static bool dom_chars_ok(const char *value, size_t limit, bool lower_only) {
    return dom_span_ok(value, strlen(value), limit, lower_only);
}

int dom_check_name(const char *value, char *err) {
    if (!dom_chars_ok(value, 40, true)) {
        strcpy(err, "VALUE");
        return -1;
    }
    return 0;
}

int dom_check_title(const char *value, char *err) {
    if (!dom_chars_ok(value, 40, false)) {
        strcpy(err, "VALUE");
        return -1;
    }
    return 0;
}

int dom_check_visibility(const char *value, char *err) {
    if (strcmp(value, "private") != 0 && strcmp(value, "shared") != 0) {
        strcpy(err, "VALUE");
        return -1;
    }
    return 0;
}

int dom_parse_tags(const char *raw, Note *note, char *err) {
    const char *start;
    int parts = 1;
    size_t i;
    note->tag_count = 0;
    if (strcmp(raw, "-") == 0) {
        return 0;
    }
    for (i = 0; raw[i] != '\0'; i++) {
        if (raw[i] == ',') {
            parts++;
        }
    }
    if (parts > NC_TAGS_MAX) {
        strcpy(err, "ARGS");
        return -1;
    }
    start = raw;
    while (true) {
        const char *comma = strchr(start, ',');
        size_t len = comma == NULL ? strlen(start) : (size_t)(comma - start);
        int pos;
        int at;
        char tag[NC_TAG_MAX];
        if (len >= NC_TAG_MAX || !dom_span_ok(start, len, 12, true)) {
            strcpy(err, "VALUE");
            return -1;
        }
        memcpy(tag, start, len);
        tag[len] = '\0';
        pos = 0;
        while (pos < note->tag_count && strcmp(note->tags[pos], tag) < 0) {
            pos++;
        }
        if (pos < note->tag_count && strcmp(note->tags[pos], tag) == 0) {
            /* duplicate tag, skip */
        } else {
            for (at = note->tag_count; at > pos; at--) {
                memcpy(note->tags[at], note->tags[at - 1], NC_TAG_MAX);
            }
            memcpy(note->tags[pos], tag, len + 1);
            note->tag_count++;
        }
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    return 0;
}

void dom_canonical_tags(const Note *note, char *buf, size_t size) {
    int i;
    size_t used = 0;
    if (note->tag_count == 0) {
        snprintf(buf, size, "-");
        return;
    }
    buf[0] = '\0';
    for (i = 0; i < note->tag_count; i++) {
        int written = snprintf(buf + used, size - used, "%s%s",
                               i == 0 ? "" : ",", note->tags[i]);
        if (written < 0 || (size_t)written >= size - used) {
            break;
        }
        used += (size_t)written;
    }
}

void dom_note_row(const Note *note, char *buf, size_t size) {
    char tags[NC_LINE_MAX];
    dom_canonical_tags(note, tags, sizeof(tags));
    snprintf(buf, size, "N %lld %s %s %lld %lld", (long long)note->id,
             note->title, tags, (long long)note->words, (long long)note->pinned);
}

void dom_note_detail(const Note *note, char *buf, size_t size) {
    char tags[NC_LINE_MAX];
    dom_canonical_tags(note, tags, sizeof(tags));
    snprintf(buf, size, "title=%s tags=%s words=%lld pinned=%lld", note->title,
             tags, (long long)note->words, (long long)note->pinned);
}

int dom_check_words(int64_t value, char *err) {
    if (value < 0 || value > NC_WORDS_MAX) {
        strcpy(err, "VALUE");
        return -1;
    }
    return 0;
}

int dom_check_pinned(int64_t value, char *err) {
    if (value != 0 && value != 1) {
        strcpy(err, "VALUE");
        return -1;
    }
    return 0;
}

int64_t dom_lower_median(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

void dom_copy_note(Note *target, const Note *source) {
    memcpy(target, source, sizeof(Note));
}
