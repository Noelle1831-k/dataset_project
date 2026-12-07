#include "common.h"

static const char *LANGUAGES[] = {
    "c", "cpp", "cs", "go", "java", "js", "php", "py", "rb", "rs", "ts"
};
static const int LANGUAGE_COUNT = 11;

static bool tag_valid(const char *tag) {
    const size_t length = strlen(tag);
    if (length == 0 || length >= TAG_NAME_CAP) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const unsigned char ch = (unsigned char)tag[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

int dom_split_tags(const char *tags, char out[][TAG_NAME_CAP], int cap) {
    if (tags == NULL || *tags == '\0') {
        return 0;
    }
    int count = 0;
    const char *start = tags;
    while (true) {
        const char *comma = strchr(start, ',');
        const size_t length = comma == NULL ? strlen(start) : (size_t)(comma - start);
        if (length == 0 || length >= TAG_NAME_CAP || count >= cap) {
            return -1;
        }
        memcpy(out[count], start, length);
        out[count][length] = '\0';
        ++count;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    return count;
}

StatusCode dom_normalize_tags(const char *raw, char *out, size_t cap) {
    if (raw == NULL) {
        return ST_BAD_TAGS;
    }
    if (*raw == '\0' || strcmp(raw, "-") == 0) {
        if (cap < 1) {
            return ST_CAPACITY;
        }
        out[0] = '\0';
        return ST_OK;
    }
    char pieces[MAX_TAGS][TAG_NAME_CAP];
    const int count = dom_split_tags(raw, pieces, MAX_TAGS);
    if (count <= 0) {
        return ST_BAD_TAGS;
    }
    for (int index = 0; index < count; ++index) {
        if (!tag_valid(pieces[index])) {
            return ST_BAD_TAGS;
        }
        for (int prior = 0; prior < index; ++prior) {
            if (strcmp(pieces[prior], pieces[index]) == 0) {
                return ST_BAD_TAGS;
            }
        }
    }
    for (int left = 0; left < count; ++left) {
        for (int right = left + 1; right < count; ++right) {
            if (strcmp(pieces[left], pieces[right]) > 0) {
                char swap[TAG_NAME_CAP];
                memcpy(swap, pieces[left], TAG_NAME_CAP);
                memcpy(pieces[left], pieces[right], TAG_NAME_CAP);
                memcpy(pieces[right], swap, TAG_NAME_CAP);
            }
        }
    }
    size_t used = 0;
    for (int index = 0; index < count; ++index) {
        const size_t length = strlen(pieces[index]);
        if (used + length + (index > 0 ? 1 : 0) + 1 > cap) {
            return ST_CAPACITY;
        }
        if (index > 0) {
            out[used++] = ',';
        }
        memcpy(out + used, pieces[index], length);
        used += length;
    }
    out[used] = '\0';
    return ST_OK;
}

StatusCode dom_validate_lang(const char *raw, char *out, size_t cap) {
    if (raw == NULL) {
        return ST_BAD_LANG;
    }
    char lower[LANG_CAP];
    const size_t length = strlen(raw);
    if (length == 0 || length >= LANG_CAP) {
        return ST_BAD_LANG;
    }
    for (size_t index = 0; index < length; ++index) {
        lower[index] = (char)tolower((unsigned char)raw[index]);
    }
    lower[length] = '\0';
    for (int index = 0; index < LANGUAGE_COUNT; ++index) {
        if (strcmp(lower, LANGUAGES[index]) == 0) {
            if (cap < length + 1) {
                return ST_CAPACITY;
            }
            memcpy(out, lower, length + 1);
            return ST_OK;
        }
    }
    return ST_BAD_LANG;
}

StatusCode dom_validate_title(const char *raw, char *out, size_t cap) {
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    const size_t length = strlen(raw);
    if (length == 0 || length >= TITLE_CAP) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        const unsigned char ch = (unsigned char)raw[index];
        if (!isalnum(ch) && strchr("_.:+-/", ch) == NULL) {
            return ST_BAD_ARG;
        }
    }
    if (cap < length + 1) {
        return ST_CAPACITY;
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode dom_build(const Fields *fields, int64_t id, Snippet *out) {
    static const char *const allowed[] = {"id", "lang", "title", "tags", "lines", "quality"};
    static const char *const required[] = {"lang", "title", "tags", "lines", "quality"};
    StatusCode status = lex_reject_unknown(fields, allowed, 6);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, required, 5);
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    status = dom_validate_lang(lex_get(fields, "lang"), out->lang, sizeof(out->lang));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_title(lex_get(fields, "title"), out->title, sizeof(out->title));
    if (status != ST_OK) {
        return status;
    }
    status = dom_normalize_tags(lex_get(fields, "tags"), out->tags, sizeof(out->tags));
    if (status != ST_OK) {
        return status;
    }
    status = lex_must_int(fields, "lines", 0, MAX_LINES, &out->lines);
    if (status != ST_OK) {
        return status;
    }
    int64_t quality = 0;
    status = lex_must_int(fields, "quality", 0, 100, &quality);
    if (status != ST_OK) {
        return status;
    }
    out->quality = (int)quality;
    return ST_OK;
}

StatusCode dom_apply_update(const Snippet *old, const Fields *fields, Snippet *out) {
    static const char *const allowed[] = {"lang", "title", "tags", "lines", "quality"};
    StatusCode status = lex_reject_unknown(fields, allowed, 5);
    if (status != ST_OK) {
        return status;
    }
    if (fields->count == 0) {
        return ST_BAD_ARG;
    }
    memcpy(out, old, sizeof(*out));
    if (lex_has(fields, "lang")) {
        status = dom_validate_lang(lex_get(fields, "lang"), out->lang, sizeof(out->lang));
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "title")) {
        status = dom_validate_title(lex_get(fields, "title"), out->title, sizeof(out->title));
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "tags")) {
        status = dom_normalize_tags(lex_get(fields, "tags"), out->tags, sizeof(out->tags));
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "lines")) {
        status = lex_must_int(fields, "lines", 0, MAX_LINES, &out->lines);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "quality")) {
        int64_t quality = 0;
        status = lex_must_int(fields, "quality", 0, 100, &quality);
        if (status != ST_OK) {
            return status;
        }
        out->quality = (int)quality;
    }
    return ST_OK;
}
