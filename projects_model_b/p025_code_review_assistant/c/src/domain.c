#include "common.h"

int dom_weight(const char *severity) {
    if (strcmp(severity, "LOW") == 0) return 10;
    if (strcmp(severity, "MEDIUM") == 0) return 25;
    if (strcmp(severity, "HIGH") == 0) return 50;
    if (strcmp(severity, "CRITICAL") == 0) return 90;
    return -1;
}

static bool dom_lang(const char *lang) {
    return strcmp(lang, "py") == 0 || strcmp(lang, "js") == 0 || strcmp(lang, "cpp") == 0 || strcmp(lang, "c") == 0;
}

StatusCode dom_file(const char *id, const char *lang, const char *loc, FileRec *out) {
    if (!lex_id(id) || !dom_lang(lang)) return ST_BAD_ARG;
    int64_t value = 0;
    StatusCode status = lex_int(loc, 1, 1000000, &value);
    if (status != ST_OK) return status;
    strcpy(out->id, id);
    strcpy(out->lang, lang);
    out->loc = value;
    return ST_OK;
}

StatusCode dom_severity(const char *value) {
    return dom_weight(value) > 0 ? ST_OK : ST_BAD_ARG;
}

StatusCode dom_line(const char *value, int64_t file_loc, int64_t *out) {
    return lex_int(value, 1, file_loc, out);
}

StatusCode dom_issue(const char *id, const char *file_id, const char *rule, const char *severity,
                     const char *line, int64_t file_loc, IssueRec *out) {
    if (!lex_id(id) || !lex_id(file_id) || !lex_rule(rule) || dom_weight(severity) < 0) return ST_BAD_ARG;
    int64_t number = 0;
    StatusCode status = lex_int(line, 1, 1000000, &number);
    if (status != ST_OK) return status;
    if (number > file_loc) return ST_RANGE;
    strcpy(out->id, id);
    strcpy(out->file_id, file_id);
    strcpy(out->rule, rule);
    strcpy(out->severity, severity);
    out->line = number;
    return ST_OK;
}
