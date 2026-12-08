#include "common.h"

const char *dom_status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_LIMIT: return "LIMIT";
        case ST_DUP: return "DUP_ID";
        case ST_BAD_ID: return "BAD_ID";
        case ST_SYNTAX: return "SYNTAX";
        case ST_OK: return NULL;
    }
    return "ARG";
}

bool dom_valid_token(const char *text, size_t maximum) {
    size_t index;
    if (text == NULL) {
        return false;
    }
    const size_t length = strlen(text);
    if (length == 0 || length > maximum) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        const char ch = text[index];
        const bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool dom_valid_id(const char *text) {
    return dom_valid_token(text, MAX_ID);
}

bool dom_make_series(const char *id, const char *label, Series *out) {
    if (!dom_valid_token(id, MAX_ID) || !dom_valid_token(label, MAX_LABEL)) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->label, sizeof(out->label), "%s", label);
    return true;
}

bool dom_append_value(Series *series, int64_t value) {
    if (series->n >= (size_t)MAX_POINTS) {
        return false;
    }
    series->values[series->n] = value;
    series->n += 1;
    return true;
}

void dom_out_add(Output *out, const char *format, ...) {
    va_list args;
    if (out->count >= (size_t)MAX_OUT_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(out->lines[out->count], MAX_OUT_TEXT, format, args);
    va_end(args);
    out->count += 1;
}
