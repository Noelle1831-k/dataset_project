#include "common.h"

const char *st_text(StatusCode status)
{
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_SYNTAX: return "BAD_SYNTAX";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_INVALID_ID: return "INVALID_ID";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_DUP_FIELD: return "DUP_FIELD";
        case ST_MISSING_FIELD: return "MISSING_FIELD";
        case ST_BAD_VALUE: return "BAD_VALUE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_UNDERFLOW: return "UNDERFLOW";
        case ST_FULL: return "FULL";
    }
    return "INTERNAL";
}

DomEstimate dom_estimate(const DomProject *project)
{
    DomEstimate result;
    result.compile = (project->loc * project->complexity + 999) / 1000;
    result.link = project->modules * 3;
    result.coordination = (project->modules * 8 + project->team - 1) / project->team;
    result.total = 5 + result.compile + result.link + result.coordination;
    return result;
}

const char *dom_status_for(int64_t total)
{
    if (total <= 60) {
        return "FAST";
    }
    if (total <= 180) {
        return "NORMAL";
    }
    return "SLOW";
}

StatusCode dom_check(const DomProject *project)
{
    if (project->modules < 1 || project->modules > 100000) {
        return ST_BAD_VALUE;
    }
    if (project->loc < 0 || project->loc > 10000000) {
        return ST_BAD_VALUE;
    }
    if (project->complexity < 1 || project->complexity > 1000) {
        return ST_BAD_VALUE;
    }
    if (project->team < 1 || project->team > 100000) {
        return ST_BAD_VALUE;
    }
    return ST_OK;
}

StatusCode dom_build(const char *ident, const LexFields *fields, DomProject *out)
{
    const char *names[] = {"modules", "loc", "complexity", "team"};
    for (int index = 0; index < 4; ++index) {
        if (lex_get(fields, names[index]) == NULL) {
            return ST_MISSING_FIELD;
        }
    }
    snprintf(out->ident, ID_CAP, "%s", ident);
    out->modules = strtoll(lex_get(fields, "modules"), NULL, 10);
    out->loc = strtoll(lex_get(fields, "loc"), NULL, 10);
    out->complexity = strtoll(lex_get(fields, "complexity"), NULL, 10);
    out->team = strtoll(lex_get(fields, "team"), NULL, 10);
    return dom_check(out);
}

StatusCode dom_apply(DomProject *project, const LexFields *fields)
{
    for (int index = 0; index < fields->count; ++index) {
        const char *key = fields->keys[index];
        int64_t value = strtoll(fields->vals[index], NULL, 10);
        if (strcmp(key, "modules") == 0) {
            project->modules = value;
        } else if (strcmp(key, "loc") == 0) {
            project->loc = value;
        } else if (strcmp(key, "complexity") == 0) {
            project->complexity = value;
        } else if (strcmp(key, "team") == 0) {
            project->team = value;
        } else {
            return ST_BAD_FIELD;
        }
    }
    return dom_check(project);
}
