#include "common.h"

void out_init(StrList *list)
{
    list->items = NULL;
    list->size = 0;
    list->cap = 0;
}

void out_free(StrList *list)
{
    if (list->items != NULL) {
        for (size_t i = 0; i < list->size; i++) {
            free(list->items[i]);
        }
        free(list->items);
    }
    list->items = NULL;
    list->size = 0;
    list->cap = 0;
}

void out_push(StrList *list, const char *text)
{
    if (list->size == list->cap) {
        size_t next = list->cap == 0 ? 8 : list->cap * 2;
        char **grown = (char **)realloc(list->items, next * sizeof(char *));
        if (grown == NULL) {
            return;
        }
        list->items = grown;
        list->cap = next;
    }
    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, text, len + 1);
    list->items[list->size] = copy;
    list->size++;
}

void met_row(StrList *lines, const Record *record)
{
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer),
             "%" PRId64 " %s eff=%" PRId64 " class=%s time=%" PRId64 " space=%" PRId64,
             record->rid, record->lang, dom_efficiency(record),
             dom_classify(record->time), record->time, record->space);
    out_push(lines, buffer);
}

void met_rank(StrList *lines, int position, const Record *record,
              int metric_index, int64_t value)
{
    static const char *const kMetricNames[3] = {"eff", "time", "space"};
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer), "%d %" PRId64 " %s=%" PRId64 " eff=%" PRId64,
             position, record->rid, kMetricNames[metric_index], value,
             dom_efficiency(record));
    out_push(lines, buffer);
}

void met_report(StrList *lines, const Record *record)
{
    char buffer[LINE_CAP];
    int64_t score = dom_efficiency(record);
    snprintf(buffer, sizeof(buffer),
             "REPORT %" PRId64 " lang=%s time=%" PRId64 " space=%" PRId64
             " loops=%" PRId64 " depth=%" PRId64 " class=%s eff=%" PRId64
             " total=%" PRId64 " verdict=%s",
             record->rid, record->lang, record->time, record->space, record->loops,
             record->depth, dom_classify(record->time), score,
             dom_total_units(record), dom_verdict(score));
    out_push(lines, buffer);
}

void met_filter_header(StrList *lines, size_t count)
{
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer), "FILTER count=%zu", count);
    out_push(lines, buffer);
}

void met_board_header(StrList *lines, size_t count, int metric_index)
{
    static const char *const kMetricNames[3] = {"eff", "time", "space"};
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer), "LEADERBOARD count=%zu metric=%s",
             count, kMetricNames[metric_index]);
    out_push(lines, buffer);
}

static int met_compare_scores(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void met_inspect(StrList *lines, const RecordList *records, const Registry *reg,
                 const Journal *journal)
{
    size_t count = records->size;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t outliers = 0;
    int64_t *scores = NULL;
    if (count > 0) {
        scores = (int64_t *)malloc(count * sizeof(int64_t));
    }
    if (scores != NULL) {
        for (size_t i = 0; i < count; i++) {
            scores[i] = dom_efficiency(&records->items[i]);
        }
        qsort(scores, count, sizeof(int64_t), met_compare_scores);
        int64_t total = 0;
        for (size_t i = 0; i < count; i++) {
            total += scores[i];
            if (scores[i] < 4000) {
                outliers++;
            }
        }
        mean = total / (int64_t)count;
        if (count % 2 == 1) {
            median = scores[count / 2];
        } else {
            median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
        }
        int64_t index = (90 * (int64_t)count + 99) / 100 - 1;
        if (index < 0) {
            index = 0;
        }
        if (index >= (int64_t)count) {
            index = (int64_t)count - 1;
        }
        p90 = scores[index];
        free(scores);
    }
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer),
             "INSPECT count=%zu mean_eff=%" PRId64 " median_eff=%" PRId64
             " p90_eff=%" PRId64 " outliers=%" PRId64 " mutations=%" PRId64
             " journal=%zu",
             count, mean, median, p90, outliers, reg->mutations, jrn_depth(journal));
    out_push(lines, buffer);
}
