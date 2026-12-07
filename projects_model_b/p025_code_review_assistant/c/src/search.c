#include "common.h"

static int sort_mode = 0;
static const char *const FILTER_KEYS[] = {"file", "lang", "severity", "rule", "minline", "maxline", "sort", "limit", NULL};

static int cmp_issue(const void *left, const void *right) {
    const IssueRec *a = (const IssueRec *)left;
    const IssueRec *b = (const IssueRec *)right;
    if (sort_mode == 1) {
        int aw = dom_weight(a->severity);
        int bw = dom_weight(b->severity);
        if (aw != bw) return bw - aw;
    } else if (sort_mode == 2 && a->line != b->line) {
        return a->line < b->line ? -1 : 1;
    }
    if (sort_mode == 2) {
        int file_order = strcmp(a->file_id, b->file_id);
        if (file_order != 0) return file_order;
    }
    return strcmp(a->id, b->id);
}

static int cmp_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->risk != b->risk) return a->risk > b->risk ? -1 : 1;
    if (a->open != b->open) return a->open > b->open ? -1 : 1;
    return strcmp(a->file_id, b->file_id);
}

StatusCode srch_filter(const Registry *registry, const Args *args, IssueRec *out, int *count) {
    StatusCode status = lex_only(args, FILTER_KEYS);
    if (status != ST_OK) return status;
    const char *file_id = lex_get(args, "file");
    if (file_id != NULL && reg_file((Registry *)registry, file_id) == NULL) return ST_NOT_FOUND;
    const char *lang = lex_get(args, "lang");
    if (lang != NULL && strcmp(lang, "py") != 0 && strcmp(lang, "js") != 0 && strcmp(lang, "cpp") != 0 && strcmp(lang, "c") != 0) return ST_BAD_ARG;
    const char *severity = lex_get(args, "severity");
    if (severity != NULL && dom_weight(severity) < 0) return ST_BAD_ARG;
    const char *rule = lex_get(args, "rule");
    if (rule != NULL && !lex_rule(rule)) return ST_BAD_ARG;
    int64_t low = 0, high = 0;
    status = lex_int(lex_get(args, "minline") == NULL ? "0" : lex_get(args, "minline"), 0, 1000000, &low);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(args, "maxline") == NULL ? "1000000" : lex_get(args, "maxline"), 0, 1000000, &high);
    if (status != ST_OK) return status;
    if (low > high) return ST_RANGE;
    const char *order = lex_get(args, "sort") == NULL ? "id" : lex_get(args, "sort");
    if (strcmp(order, "id") == 0) sort_mode = 0;
    else if (strcmp(order, "risk") == 0) sort_mode = 1;
    else if (strcmp(order, "line") == 0) sort_mode = 2;
    else return ST_BAD_ARG;
    int64_t limit = 0;
    status = lex_int(lex_get(args, "limit") == NULL ? "500" : lex_get(args, "limit"), 1, 500, &limit);
    if (status != ST_OK) return status;
    *count = 0;
    for (int i = 0; i < registry->nissues; i++) {
        const IssueRec *record = &registry->issues[i];
        const FileRec *source = reg_file((Registry *)registry, record->file_id);
        if (file_id != NULL && strcmp(record->file_id, file_id) != 0) continue;
        if (lang != NULL && strcmp(source->lang, lang) != 0) continue;
        if (severity != NULL && strcmp(record->severity, severity) != 0) continue;
        if (rule != NULL && strcmp(record->rule, rule) != 0) continue;
        if (record->line < low || record->line > high) continue;
        out[*count] = *record;
        (*count)++;
    }
    qsort(out, (size_t)*count, sizeof(IssueRec), cmp_issue);
    if (*count > limit) *count = (int)limit;
    return ST_OK;
}

StatusCode srch_rank(const Registry *registry, int64_t top, RankRow *rows, int *count) {
    *count = 0;
    for (int i = 0; i < registry->nfiles; i++) {
        RankRow row;
        row.open = 0;
        row.risk = 0;
        strcpy(row.file_id, registry->files[i].id);
        for (int j = 0; j < registry->nissues; j++) {
            if (strcmp(registry->issues[j].file_id, row.file_id) == 0) {
                row.open++;
                row.risk += dom_weight(registry->issues[j].severity);
            }
        }
        if (row.open > 0) rows[(*count)++] = row;
    }
    qsort(rows, (size_t)*count, sizeof(RankRow), cmp_rank);
    if (*count > top) *count = (int)top;
    return ST_OK;
}
