#include "common.h"

bool dom_text_valid(const char *value) {
    size_t length = strlen(value);
    size_t index = 0;
    if (length == 0 || length > 32) {
        return false;
    }
    for (index = 0; index < length; index += 1) {
        unsigned char byte = (unsigned char)value[index];
        if (!isalnum(byte) && value[index] != '_' && value[index] != '-') {
            return false;
        }
    }
    return true;
}

void dom_lower(const char *input, char *out, size_t cap) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    for (index = 0; input[index] != '\0' && index + 1 < cap; index += 1) {
        out[index] = (char)tolower((unsigned char)input[index]);
    }
    out[index] = '\0';
}

int dom_compare_ci(const char *left, const char *right) {
    size_t index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        int a = tolower((unsigned char)left[index]);
        int b = tolower((unsigned char)right[index]);
        if (a != b) {
            return a < b ? -1 : 1;
        }
        index += 1;
    }
    if (left[index] == right[index]) {
        return 0;
    }
    return left[index] == '\0' ? -1 : 1;
}

static bool check_text(const char *value, bool category) {
    if (!dom_text_valid(value)) {
        return false;
    }
    if (category && strlen(value) > 16) {
        return false;
    }
    return true;
}

StatusCode dom_make_source(const char *id, const char *title, const char *category,
                           int64_t pages, int64_t quality, DomSource *out) {
    memset(out, 0, sizeof(*out));
    if (!check_text(title, false) || !check_text(category, true)) {
        return ST_BAD_ARG;
    }
    if (pages < 1 || pages > 100000 || quality < 0 || quality > 1000) {
        return ST_DOMAIN;
    }
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->title, title, strlen(title) + 1);
    memcpy(out->category, category, strlen(category) + 1);
    out->pages = pages;
    out->quality = quality;
    return ST_OK;
}

void dom_source_free(DomSource *source) {
    free(source->spans);
    source->spans = NULL;
    source->span_count = 0;
    source->span_cap = 0;
}

StatusCode dom_clone_source(const DomSource *source, DomSource *out) {
    memset(out, 0, sizeof(*out));
    out->pages = source->pages;
    out->quality = source->quality;
    out->span_count = source->span_count;
    memcpy(out->id, source->id, sizeof(out->id));
    memcpy(out->title, source->title, sizeof(out->title));
    memcpy(out->category, source->category, sizeof(out->category));
    if (source->span_count > 0) {
        out->spans = (Span *)malloc(sizeof(Span) * (size_t)source->span_count);
        if (out->spans == NULL) {
            return ST_DOMAIN;
        }
        memcpy(out->spans, source->spans, sizeof(Span) * (size_t)source->span_count);
        out->span_cap = source->span_count;
    }
    return ST_OK;
}

StatusCode dom_apply_update(DomSource *source, const char *field, const char *raw) {
    int64_t value = 0;
    StatusCode status = ST_OK;
    if (strcmp(field, "title") == 0 || strcmp(field, "category") == 0) {
        if (!check_text(raw, strcmp(field, "category") == 0)) {
            return ST_BAD_ARG;
        }
        if (strcmp(field, "title") == 0) {
            memcpy(source->title, raw, strlen(raw) + 1);
        } else {
            memcpy(source->category, raw, strlen(raw) + 1);
        }
        return ST_OK;
    }
    if (strcmp(field, "pages") != 0 && strcmp(field, "quality") != 0) {
        return ST_BAD_ARG;
    }
    status = lex_int(raw, strcmp(field, "pages") == 0 ? 1 : 0,
                     strcmp(field, "pages") == 0 ? 100000 : 1000, &value);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(field, "pages") == 0) {
        int index = 0;
        for (index = 0; index < source->span_count; index += 1) {
            if ((int64_t)source->spans[index].end > value) {
                return ST_DOMAIN;
            }
        }
        source->pages = value;
    } else {
        source->quality = value;
    }
    return ST_OK;
}

StatusCode dom_merge_span(DomSource *source, int64_t start, int64_t end) {
    Span *merged = NULL;
    int index = 0;
    int count = 0;
    int64_t low = start;
    int64_t high = end;
    if (start < 0 || end > 100000 || start >= end) {
        return ST_DOMAIN;
    }
    merged = (Span *)malloc(sizeof(Span) * (size_t)(source->span_count + 1));
    if (merged == NULL) {
        return ST_DOMAIN;
    }
    for (index = 0; index < source->span_count; index += 1) {
        Span span = source->spans[index];
        if (span.end < low || span.start > high) {
            merged[count] = span;
            count += 1;
        } else {
            if (span.start < low) {
                low = span.start;
            }
            if (span.end > high) {
                high = span.end;
            }
        }
    }
    merged[count].start = low;
    merged[count].end = high;
    count += 1;
    free(source->spans);
    source->spans = merged;
    source->span_count = count;
    source->span_cap = count;
    return ST_OK;
}

int64_t dom_coverage_bp(const DomSource *source) {
    int64_t covered = 0;
    int index = 0;
    if (source->pages <= 0) {
        return 0;
    }
    for (index = 0; index < source->span_count; index += 1) {
        covered += source->spans[index].end - source->spans[index].start;
    }
    return covered * 10000 / source->pages;
}
