#include "common.h"

static const char *const FILTER_KEYS[] = {
    "fmt", "status", "src", "dst", "mincues", "maxcues", "by", "k"
};
static const char *const SORT_FIELDS[] = {"id", "cues", "chars", "cost", "coverage"};
static const char *sort_by = NULL;

static int64_t project_value(const Project *project, const char *field)
{
    if (strcmp(field, "cues") == 0) return project->cues;
    if (strcmp(field, "chars") == 0) return project->chars;
    if (strcmp(field, "cost") == 0) return project->cost;
    if (strcmp(field, "coverage") == 0) return project->coverage;
    return 0;
}

static int cmp_rows(const void *left, const void *right)
{
    const Project *a = *(Project *const *)left;
    const Project *b = *(Project *const *)right;
    if (strcmp(sort_by, "id") == 0) {
        return strcmp(a->pid, b->pid);
    }
    {
        int64_t va = project_value(a, sort_by);
        int64_t vb = project_value(b, sort_by);
        if (va != vb) {
            return va > vb ? -1 : 1;
        }
    }
    return strcmp(a->pid, b->pid);
}

static bool row_matches(const Project *project, bool has_fmt, const char *fmt,
                        bool has_status, const char *status,
                        bool has_src, const char *src,
                        bool has_dst, const char *dst,
                        int64_t low, int64_t high)
{
    if (has_fmt && strcmp(project->fmt, fmt) != 0) return false;
    if (has_status && strcmp(project->status, status) != 0) return false;
    if (has_src && strcmp(project->src, src) != 0) return false;
    if (has_dst && strcmp(project->dst, dst) != 0) return false;
    if (low >= 0 && project->cues < low) return false;
    if (high >= 0 && project->cues > high) return false;
    return true;
}

StatusCode srch_filter(Registry *reg, const Line *line, TextBuf *out)
{
    StatusCode st;
    char fmt[8];
    char status[12];
    char src[8];
    char dst[8];
    char by[12];
    bool has_fmt = false;
    bool has_status = false;
    bool has_src = false;
    bool has_dst = false;
    int64_t limit = -1;
    int64_t low = -1;
    int64_t high = -1;
    size_t count = 0;
    size_t i;
    size_t kept = 0;
    Project **rows = NULL;
    st = lex_has_only(line, FILTER_KEYS, 8);
    if (st != ST_OK) return st;
    if (lex_field(line, "fmt") != NULL) {
        st = lex_parse_enum(lex_field(line, "fmt"), FORMAT_NAMES, 2, fmt, sizeof(fmt));
        if (st != ST_OK) return st;
        has_fmt = true;
    }
    if (lex_field(line, "status") != NULL) {
        st = lex_parse_enum(lex_field(line, "status"), STATUS_NAMES, 4,
                            status, sizeof(status));
        if (st != ST_OK) return st;
        has_status = true;
    }
    if (lex_field(line, "src") != NULL) {
        st = lex_parse_enum(lex_field(line, "src"), LANG_NAMES, 10, src, sizeof(src));
        if (st != ST_OK) return st;
        has_src = true;
    }
    if (lex_field(line, "dst") != NULL) {
        st = lex_parse_enum(lex_field(line, "dst"), LANG_NAMES, 10, dst, sizeof(dst));
        if (st != ST_OK) return st;
        has_dst = true;
    }
    if (lex_field(line, "by") != NULL) {
        st = lex_parse_enum(lex_field(line, "by"), SORT_FIELDS, 5, by, sizeof(by));
        if (st != ST_OK) return st;
    } else {
        snprintf(by, sizeof(by), "id");
    }
    if (lex_field(line, "k") != NULL) {
        st = lex_parse_int(lex_field(line, "k"), 1, 1000, &limit);
        if (st != ST_OK) return st;
    }
    if (lex_field(line, "mincues") != NULL) {
        st = lex_parse_int(lex_field(line, "mincues"), 0, MAX_CUES, &low);
        if (st != ST_OK) return st;
    }
    if (lex_field(line, "maxcues") != NULL) {
        st = lex_parse_int(lex_field(line, "maxcues"), 0, MAX_CUES, &high);
        if (st != ST_OK) return st;
    }
    if (low >= 0 && high >= 0 && low > high) return ST_RANGE;
    rows = reg_all_sorted(reg, &count);
    for (i = 0; i < count; i++) {
        if (row_matches(rows[i], has_fmt, fmt, has_status, status,
                        has_src, src, has_dst, dst, low, high)) {
            rows[kept++] = rows[i];
        }
    }
    sort_by = by;
    qsort(rows, kept, sizeof(Project *), cmp_rows);
    if (limit > 0 && (int64_t)kept > limit) {
        kept = (size_t)limit;
    }
    for (i = 0; i < kept; i++) {
        char buffer[256];
        met_render_row(rows[i], buffer, sizeof(buffer));
        if (!tb_add(out, buffer)) {
            free(rows);
            return ST_EMPTY;
        }
    }
    free(rows);
    return tb_printf(out, "COUNT n=%" PRId64, (int64_t)kept) ? ST_OK : ST_EMPTY;
}

StatusCode srch_leaderboard(Registry *reg, const Line *line, TextBuf *out)
{
    StatusCode st;
    char by[12];
    int64_t limit;
    size_t count = 0;
    size_t i;
    Project **rows;
    st = lex_has_only(line, (const char *const[]){ "k", "by" }, 2);
    if (st != ST_OK) return st;
    st = lex_parse_enum(lex_field(line, "by"), SORT_FIELDS, 5, by, sizeof(by));
    if (st != ST_OK) return st;
    if (strcmp(by, "id") == 0) return ST_ARG;
    st = lex_parse_int(lex_field(line, "k"), 1, 500, &limit);
    if (st != ST_OK) return st;
    rows = reg_all_sorted(reg, &count);
    sort_by = by;
    qsort(rows, count, sizeof(Project *), cmp_rows);
    for (i = 0; i < count && (int64_t)i < limit; i++) {
        if (!tb_printf(out, "RANK n=%" PRId64 " id=%s value=%" PRId64,
                       (int64_t)i + 1, rows[i]->pid,
                       project_value(rows[i], by))) {
            free(rows);
            return ST_EMPTY;
        }
    }
    if (count == 0) {
        if (!tb_add(out, "RANK none=1")) {
            free(rows);
            return ST_EMPTY;
        }
    }
    free(rows);
    return ST_OK;
}
