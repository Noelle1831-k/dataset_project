#include "common.h"

int64_t dom_score(const Threat *threat) {
    return threat->severity * 2000 + threat->confidence / 2;
}

bool dom_alert(const Threat *threat) {
    return dom_score(threat) >= 12000;
}

StatusCode dom_build(const ParsedLine *line, Threat *out, const char **err) {
    const char *ident = lex_arg(line, "id");
    const char *category = lex_arg(line, "category");
    const char *severity = lex_arg(line, "severity");
    const char *confidence = lex_arg(line, "confidence");
    const char *source = lex_arg(line, "source");
    const char *status = lex_arg(line, "status");
    if (ident == NULL || category == NULL || severity == NULL || confidence == NULL ||
        source == NULL) {
        *err = "ARG_MISSING";
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    if (lex_id(ident, out->ident, err) != ST_OK ||
        lex_word(category, out->category, err) != ST_OK ||
        lex_int(severity, 1, 5, &out->severity, err) != ST_OK ||
        lex_int(confidence, 0, 10000, &out->confidence, err) != ST_OK ||
        lex_word(source, out->source, err) != ST_OK) {
        return ST_VALUE;
    }
    lex_upper(out->category);
    lex_lower(out->source);
    if (status == NULL) {
        snprintf(out->status, STATUS_SIZE, "OPEN");
    } else if (lex_status(status, out->status, err) != ST_OK) {
        return ST_VALUE;
    }
    return ST_OK;
}

StatusCode dom_update(const Threat *threat, const char *field, const char *value,
                      Threat *out, const char **err) {
    *out = *threat;
    if (strcmp(field, "category") == 0) {
        if (lex_word(value, out->category, err) != ST_OK) {
            return ST_VALUE;
        }
        lex_upper(out->category);
    } else if (strcmp(field, "source") == 0) {
        if (lex_word(value, out->source, err) != ST_OK) {
            return ST_VALUE;
        }
        lex_lower(out->source);
    } else if (strcmp(field, "status") == 0) {
        if (lex_status(value, out->status, err) != ST_OK) {
            return ST_VALUE;
        }
    } else if (strcmp(field, "severity") == 0) {
        if (lex_int(value, 1, 5, &out->severity, err) != ST_OK) {
            return ST_VALUE;
        }
    } else if (strcmp(field, "confidence") == 0) {
        if (lex_int(value, 0, 10000, &out->confidence, err) != ST_OK) {
            return ST_VALUE;
        }
    } else {
        *err = "VALUE";
        return ST_VALUE;
    }
    return ST_OK;
}

void dom_row(const Threat *threat, char *buffer, size_t size) {
    snprintf(buffer, size,
             "id=%s category=%s severity=%" PRId64 " confidence=%" PRId64
             " source=%s status=%s score=%" PRId64 " alert=%d",
             threat->ident, threat->category, threat->severity, threat->confidence,
             threat->source, threat->status, dom_score(threat), dom_alert(threat) ? 1 : 0);
}
