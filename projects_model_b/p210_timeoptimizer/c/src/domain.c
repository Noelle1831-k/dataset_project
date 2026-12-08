#include "common.h"

const char *dom_code(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_CONFLICT: return "CONFLICT";
        case ST_CYCLE: return "CYCLE";
        case ST_LIMIT: return "LIMIT";
        case ST_SYNTAX: return "SYNTAX";
        case ST_COMMAND: return "COMMAND";
        default: return "ARG";
    }
}

DomTask dom_clone(const DomTask *source) {
    DomTask copy;
    memcpy(&copy, source, sizeof(copy));
    return copy;
}

static bool dom_key_allowed(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "dur") == 0 ||
           strcmp(key, "prio") == 0 || strcmp(key, "due") == 0 ||
           strcmp(key, "deps") == 0 || strcmp(key, "done") == 0;
}

static bool dom_has_required(const ParseResult *request) {
    return parse_value(request, "id") != NULL && parse_value(request, "dur") != NULL &&
           parse_value(request, "prio") != NULL && parse_value(request, "due") != NULL;
}

StatusCode dom_build_task(const ParseResult *request, DomTask *out) {
    int i;
    int64_t dur = 0;
    int64_t prio = 0;
    int64_t due = 0;
    int flag;
    memset(out, 0, sizeof(*out));
    for (i = 0; i < request->nvalues; ++i) {
        if (!dom_key_allowed(request->keys[i])) {
            return ST_BAD_ARG;
        }
    }
    if (!dom_has_required(request)) {
        return ST_BAD_ARG;
    }
    if (!lex_decode_id(parse_value(request, "id"), out->id) ||
        !lex_decode_int(parse_value(request, "dur"), DUR_MIN, DUR_MAX, &dur) ||
        !lex_decode_int(parse_value(request, "prio"), PR_MIN, PR_MAX, &prio) ||
        !lex_decode_int(parse_value(request, "due"), 0, DUE_MAX, &due)) {
        return ST_BAD_ARG;
    }
    out->dur = (int)dur;
    out->prio = (int)prio;
    out->due = (int)due;
    if (parse_value(request, "deps") != NULL &&
        !lex_decode_deps(parse_value(request, "deps"), out->deps, &out->ndeps)) {
        return ST_BAD_ARG;
    }
    if (parse_value(request, "done") != NULL) {
        flag = lex_decode_flag(parse_value(request, "done"));
        if (flag < 0) {
            return ST_BAD_ARG;
        }
        out->done = flag;
    }
    return ST_OK;
}

StatusCode dom_apply_update(const DomTask *current, const ParseResult *request, DomTask *out) {
    int i;
    bool changed = false;
    int64_t number = 0;
    for (i = 0; i < request->nvalues; ++i) {
        if (!dom_key_allowed(request->keys[i])) {
            return ST_BAD_ARG;
        }
    }
    if (parse_value(request, "id") == NULL) {
        return ST_BAD_ARG;
    }
    *out = dom_clone(current);
    for (i = 0; i < request->nvalues; ++i) {
        const char *key = request->keys[i];
        const char *value = request->vals[i];
        int flag;
        if (strcmp(key, "id") == 0) {
            continue;
        }
        changed = true;
        if (strcmp(key, "dur") == 0) {
            if (!lex_decode_int(value, DUR_MIN, DUR_MAX, &number)) return ST_BAD_ARG;
            out->dur = (int)number;
        } else if (strcmp(key, "prio") == 0) {
            if (!lex_decode_int(value, PR_MIN, PR_MAX, &number)) return ST_BAD_ARG;
            out->prio = (int)number;
        } else if (strcmp(key, "due") == 0) {
            if (!lex_decode_int(value, 0, DUE_MAX, &number)) return ST_BAD_ARG;
            out->due = (int)number;
        } else if (strcmp(key, "done") == 0) {
            flag = lex_decode_flag(value);
            if (flag < 0) return ST_BAD_ARG;
            out->done = flag;
        } else if (strcmp(key, "deps") == 0) {
            if (!lex_decode_deps(value, out->deps, &out->ndeps)) return ST_BAD_ARG;
        }
    }
    if (!changed) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < out->ndeps; ++i) {
        if (strcmp(out->deps[i], out->id) == 0) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
