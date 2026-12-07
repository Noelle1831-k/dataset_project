#include "common.h"

static bool valid_token(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_TOKEN_LEN) return false;
    for (size_t i = 0; i < length; i += 1) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_') return false;
    }
    return true;
}

StatusCode dom_require_token(const char *text, StatusCode error, char *dst, size_t cap) {
    if (!valid_token(text) || strlen(text) >= cap) return error;
    strcpy(dst, text);
    return ST_OK;
}

StatusCode dom_make_record(const char *id_text, const char *group,
                           const char *value_text, const char *tag, Record *out) {
    StatusCode status;
    memset(out, 0, sizeof(*out));
    status = lex_parse_i64(id_text, 1, 1000000, ST_BAD_ID, &out->id);
    if (status != ST_OK) return status;
    status = lex_parse_i64(value_text, 0, 1000000, ST_BAD_VALUE, &out->value);
    if (status != ST_OK) return status;
    status = dom_require_token(group, ST_BAD_GROUP, out->group, sizeof(out->group));
    if (status != ST_OK) return status;
    return dom_require_token(tag, ST_BAD_TAG, out->tag, sizeof(out->tag));
}
