#include "common.h"

int64_t dom_coverage_bps(int64_t total, int64_t covered) {
    return (covered * 10000) / total;
}

Band dom_band(int64_t bps, int64_t threshold) {
    if (bps >= threshold) {
        return BAND_PASS;
    }
    if (bps >= threshold - 1000) {
        return BAND_WARN;
    }
    return BAND_GAP;
}

const char *dom_band_text(Band band) {
    if (band == BAND_PASS) {
        return "PASS";
    }
    if (band == BAND_WARN) {
        return "WARN";
    }
    return "GAP";
}

bool dom_parse_band(const char *text, Band *out) {
    if (strcmp(text, "PASS") == 0) {
        *out = BAND_PASS;
        return true;
    }
    if (strcmp(text, "WARN") == 0) {
        *out = BAND_WARN;
        return true;
    }
    if (strcmp(text, "GAP") == 0) {
        *out = BAND_GAP;
        return true;
    }
    return false;
}

void dom_upper(char *text) {
    size_t index;
    for (index = 0; text[index] != '\0'; ++index) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
    }
}

void dom_lower(char *text) {
    size_t index;
    for (index = 0; text[index] != '\0'; ++index) {
        if (text[index] >= 'A' && text[index] <= 'Z') {
            text[index] = (char)(text[index] - 'A' + 'a');
        }
    }
}

bool lex_positive(const char *token, int64_t *out, ErrorCode *err) {
    if (!lex_integer(token, out, err)) {
        return false;
    }
    if (*out <= 0) {
        return err_fail(err, "RANGE");
    }
    return true;
}

bool lex_nonnegative(const char *token, int64_t *out, ErrorCode *err) {
    if (!lex_integer(token, out, err)) {
        return false;
    }
    if (*out < 0) {
        return err_fail(err, "RANGE");
    }
    return true;
}

bool lex_key_value(const char *token, char *key, size_t key_size, char *value,
                   size_t value_size, ErrorCode *err) {
    const char *equals = strchr(token, '=');
    size_t key_len;
    size_t value_len;
    if (equals == NULL || strchr(equals + 1, '=') != NULL) {
        return err_fail(err, "SYNTAX");
    }
    key_len = (size_t)(equals - token);
    value_len = strlen(equals + 1);
    if (key_len == 0 || value_len == 0 || key_len >= key_size || value_len >= value_size) {
        return err_fail(err, "SYNTAX");
    }
    memcpy(key, token, key_len);
    key[key_len] = '\0';
    memcpy(value, equals + 1, value_len);
    value[value_len] = '\0';
    return true;
}

bool lex_path(const char *token, const char **out, ErrorCode *err) {
    size_t index;
    size_t length;
    if (token == NULL) {
        return err_fail(err, "SYNTAX");
    }
    length = strlen(token);
    if (length == 0 || length > LEX_MAX_TOKEN) {
        return err_fail(err, "SYNTAX");
    }
    for (index = 0; index < length; ++index) {
        const unsigned char ch = (unsigned char)token[index];
        if (ch < 33u || ch == 127u) {
            return err_fail(err, "SYNTAX");
        }
    }
    *out = token;
    return true;
}

bool dom_build(const char *id, const char *path, int64_t total, int64_t covered,
               int64_t threshold, CoverageUnit *out, ErrorCode *err) {
    const char *checked_path = NULL;
    if (!lex_is_ident(id)) {
        return err_fail(err, "BAD_ID");
    }
    if (!lex_path(path, &checked_path, err)) {
        err_set(err, "SYNTAX");
        return false;
    }
    if (total < 1 || total > DOM_MAX_LINES) {
        return err_fail(err, "RANGE");
    }
    if (covered < 0 || covered > total) {
        return err_fail(err, "RANGE");
    }
    if (threshold < 0 || threshold > 10000) {
        return err_fail(err, "RANGE");
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->path, checked_path, strlen(checked_path) + 1);
    out->total = total;
    out->covered = covered;
    out->threshold = threshold;
    out->bps = dom_coverage_bps(total, covered);
    out->band = dom_band(out->bps, threshold);
    return true;
}

void dom_line(const CoverageUnit *unit, char *buffer, size_t size) {
    snprintf(buffer, size,
             "UNIT id=%s path=%s total=%" PRId64 " covered=%" PRId64
             " bps=%" PRId64 " threshold=%" PRId64 " status=%s",
             unit->id, unit->path, unit->total, unit->covered, unit->bps,
             unit->threshold, dom_band_text(unit->band));
}
