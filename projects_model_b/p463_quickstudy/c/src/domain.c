#include "common.h"

const char *dom_status_text(StatusCode status)
{
    switch (status) {
        case ST_OK:
            return "OK";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "ARG";
        case ST_BAD_CMD:
            return "CMD";
        case ST_DUP:
            return "DUP";
        case ST_NOT_FOUND:
            return "NOTFOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_FULL:
            return "FULL";
    }
    return "ARG";
}

bool dom_valid_word(const char *text, size_t limit, bool allow_punct)
{
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len == 0 || len > limit) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (ch < 33 || ch > 126 || ch == '=') {
            return false;
        }
        if (!allow_punct && !isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool dom_valid_id(const char *text)
{
    return dom_valid_word(text, QS_ID_MAX, false);
}

void dom_copy_summary(Summary *dst, const Summary *src)
{
    snprintf(dst->sid, sizeof(dst->sid), "%s", src->sid);
    snprintf(dst->title, sizeof(dst->title), "%s", src->title);
    snprintf(dst->category, sizeof(dst->category), "%s", src->category);
    dst->pages = src->pages;
    dst->rating = src->rating;
    dst->minutes = src->minutes;
}
