#include "common.h"

void tb_init(TextBuf *buf)
{
    memset(buf, 0, sizeof(*buf));
}

int tb_add(TextBuf *buf, const char *line)
{
    char **grown;
    char *copy;
    size_t cap;
    if (buf->len == buf->cap) {
        cap = buf->cap ? buf->cap * 2 : 8;
        grown = (char **)realloc(buf->lines, cap * sizeof(char *));
        if (!grown) {
            return 0;
        }
        buf->lines = grown;
        buf->cap = cap;
    }
    copy = (char *)malloc(strlen(line) + 1);
    if (!copy) {
        return 0;
    }
    strcpy(copy, line);
    buf->lines[buf->len++] = copy;
    return 1;
}

int tb_printf(TextBuf *buf, const char *format, ...)
{
    char temp[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(temp, sizeof(temp), format, args);
    va_end(args);
    return tb_add(buf, temp);
}

void tb_free(TextBuf *buf)
{
    size_t i;
    for (i = 0; i < buf->len; i++) {
        free(buf->lines[i]);
    }
    free(buf->lines);
    buf->lines = NULL;
    buf->len = 0;
    buf->cap = 0;
}

char *met_render_row(const Project *project, char *buf, size_t size)
{
    snprintf(buf, size,
             "ROW id=%s fmt=%s status=%s cues=%" PRId64 " chars=%" PRId64
             " cost=%" PRId64 " coverage=%" PRId64,
             project->pid, project->fmt, project->status, project->cues,
             project->chars, project->cost, project->coverage);
    return buf;
}

char *met_render_project(const Project *project, char *buf, size_t size)
{
    snprintf(buf, size,
             "STAT id=%s cues=%" PRId64 " chars=%" PRId64 " cost=%" PRId64
             " coverage=%" PRId64 " rev=%" PRId64 " status=%s segs=%" PRId64,
             project->pid, project->cues, project->chars, project->cost,
             project->coverage, project->rev, project->status, project->segs);
    return buf;
}

static int cmp_i64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_median(const int64_t *values, size_t count)
{
    int64_t *copy;
    int64_t result;
    if (count == 0) {
        return 0;
    }
    copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (!copy) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), cmp_i64);
    if (count % 2 == 1) {
        result = copy[count / 2];
    } else {
        result = (copy[count / 2 - 1] + copy[count / 2]) / 2;
    }
    free(copy);
    return result;
}

int64_t met_percentile(const int64_t *values, size_t count, int pct)
{
    int64_t *copy;
    size_t idx;
    int64_t result;
    if (count == 0) {
        return 0;
    }
    copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (!copy) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), cmp_i64);
    idx = ((count - 1) * (size_t)pct) / 100;
    result = copy[idx];
    free(copy);
    return result;
}

StatusCode met_report(Registry *reg, const Line *line, TextBuf *out)
{
    StatusCode st;
    static const char *const REPORT_KEYS[] = {"id"};
    st = lex_has_only(line, REPORT_KEYS, 1);
    if (st != ST_OK) return st;
    if (lex_field(line, "id") != NULL) {
        char pid[PID_LEN];
        char buf[256];
        Project *project;
        st = lex_parse_word(lex_field(line, "id"), 1, 24, pid, sizeof(pid));
        if (st != ST_OK) return st;
        project = reg_get(reg, pid);
        if (!project) return ST_NOT_FOUND;
        met_render_project(project, buf, sizeof(buf));
        return tb_add(out, buf) ? ST_OK : ST_EMPTY;
    }
    {
        Totals sum = reg_totals(reg);
        size_t count = 0;
        size_t i;
        Project **rows = reg_all_sorted(reg, &count);
        int64_t *costs = NULL;
        int64_t mean = 0;
        int64_t outliers = 0;
        if (count > 0) {
            costs = (int64_t *)malloc(count * sizeof(int64_t));
            if (!costs) {
                free(rows);
                return ST_EMPTY;
            }
            for (i = 0; i < count; i++) {
                costs[i] = rows[i]->cost;
            }
        }
        if (sum.count > 0) {
            mean = sum.cost / sum.count;
        }
        for (i = 0; i < count; i++) {
            if (sum.count > 0 && costs[i] > 2 * mean) {
                outliers += 1;
            }
        }
        st = tb_printf(out,
                       "STAT count=%" PRId64 " cues=%" PRId64 " chars=%" PRId64
                       " cost=%" PRId64 " mean=%" PRId64 " median=%" PRId64
                       " p90=%" PRId64 " outliers=%" PRId64,
                       sum.count, sum.cues, sum.chars, sum.cost, mean,
                       met_median(costs, count), met_percentile(costs, count, 90),
                       outliers) ? ST_OK : ST_EMPTY;
        free(costs);
        free(rows);
        return st;
    }
}
