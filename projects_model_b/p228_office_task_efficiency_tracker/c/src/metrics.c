#include "common.h"

static DomTask MET_ROWS[REG_CAP];
static int64_t MET_SCORES[REG_CAP];

static int met_compare_asc(const void *pa, const void *pb)
{
    int64_t a = *(const int64_t *)pa;
    int64_t b = *(const int64_t *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int64_t met_max(int64_t a, int64_t b)
{
    return a > b ? a : b;
}

void met_format_task(const DomTask *task, char *out, size_t cap)
{
    const char *state = task->done ? "done" : "open";
    snprintf(out, cap,
             "TASK id=%s cat=%s status=%s est=%" PRId64 " spent=%" PRId64
             " due=%" PRId64 " done_at=%" PRId64 " score=%" PRId64,
             task->tid, task->cat, state, task->est, task->spent, task->due,
             task->done_at, dom_score(task));
}

int64_t met_mean(const int64_t *values, int n)
{
    int64_t total = 0;
    int i;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        total += values[i];
    }
    return total / n;
}

int64_t met_median(const int64_t *sorted, int n)
{
    int mid;
    if (n <= 0) {
        return 0;
    }
    mid = n / 2;
    if (n % 2 == 1) {
        return sorted[mid];
    }
    return (sorted[mid - 1] + sorted[mid]) / 2;
}

int64_t met_percentile(const int64_t *sorted, int n, int percent)
{
    int index;
    if (n <= 0) {
        return 0;
    }
    index = ((n - 1) * percent) / 100;
    return sorted[index];
}

int64_t met_utilization(int64_t planned, int64_t spent)
{
    if (spent <= 0) {
        return 0;
    }
    return (planned * 10000) / spent;
}

static int met_collect(const Registry *reg, const char *want_cat, int *out_n)
{
    int i;
    int n = 0;
    for (i = 0; i < reg->count; i++) {
        const DomTask *task = &reg->items[i];
        if (!task->done) {
            continue;
        }
        if (want_cat != NULL && strcmp(task->cat, want_cat) != 0) {
            continue;
        }
        MET_ROWS[n] = *task;
        n++;
    }
    *out_n = n;
    return n;
}

static int64_t met_cat_sum(const char *name, int n, int want_est, int *out_n)
{
    int64_t total = 0;
    int count = 0;
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(MET_ROWS[i].cat, name) != 0) {
            continue;
        }
        total += want_est ? MET_ROWS[i].est : MET_ROWS[i].spent;
        count++;
    }
    *out_n = count;
    return total;
}

StatusCode met_report(const Registry *reg, const LexCommand *cmd)
{
    static const char *const REPORT_KEYS[] = { "cat" };
    const char *cat_text;
    char want_cat[WORD_MAX];
    bool has_cat = false;
    int n = 0;
    int i;
    int64_t total_est = 0;
    int64_t total_spent = 0;
    int64_t total_weighted = 0;
    int ontime = 0;
    StatusCode rc;

    rc = lex_reject_unknown(cmd, REPORT_KEYS, 1);
    if (rc != ST_OK) {
        return rc;
    }
    cat_text = lex_field(cmd, "cat");
    if (cat_text != NULL) {
        rc = dom_category(cat_text, want_cat);
        if (rc != ST_OK) {
            return ST_BAD_ARG;
        }
        has_cat = true;
    }
    met_collect(reg, has_cat ? want_cat : NULL, &n);
    if (n == 0) {
        return ST_EMPTY;
    }
    for (i = 0; i < n; i++) {
        MET_SCORES[i] = dom_score(&MET_ROWS[i]);
        total_est += MET_ROWS[i].est;
        total_spent += MET_ROWS[i].spent;
        total_weighted += MET_ROWS[i].weighted;
        if (MET_ROWS[i].done_at <= MET_ROWS[i].due) {
            ontime++;
        }
    }
    qsort(MET_SCORES, (size_t)n, sizeof(int64_t), met_compare_asc);
    printf("REPORT n=%d mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " best=%" PRId64 " worst=%" PRId64 " util=%" PRId64
           " ontime=%d focus=%" PRId64 "\n",
           n, met_mean(MET_SCORES, n), met_median(MET_SCORES, n),
           met_percentile(MET_SCORES, n, 90), MET_SCORES[n - 1], MET_SCORES[0],
           met_utilization(total_est, total_spent), ontime,
           total_weighted / met_max(1, total_spent));
    for (i = 0; i < CAT_COUNT; i++) {
        int rows = 0;
        int64_t cat_est;
        int64_t cat_spent;
        int64_t cat_scores[REG_CAP];
        int j;
        int k = 0;
        if (has_cat && strcmp(DOM_CATEGORIES[i], want_cat) != 0) {
            continue;
        }
        cat_est = met_cat_sum(DOM_CATEGORIES[i], n, 1, &rows);
        if (rows == 0) {
            continue;
        }
        cat_spent = met_cat_sum(DOM_CATEGORIES[i], n, 0, &rows);
        for (j = 0; j < n; j++) {
            if (strcmp(MET_ROWS[j].cat, DOM_CATEGORIES[i]) == 0) {
                cat_scores[k] = dom_score(&MET_ROWS[j]);
                k++;
            }
        }
        qsort(cat_scores, (size_t)k, sizeof(int64_t), met_compare_asc);
        printf("CAT cat=%s n=%d mean=%" PRId64 " util=%" PRId64 "\n",
               DOM_CATEGORIES[i], rows, met_mean(cat_scores, k),
               met_utilization(cat_est, cat_spent));
    }
    return ST_OK;
}
