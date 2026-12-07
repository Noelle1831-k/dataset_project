#include "common.h"

typedef struct {
    char owner[MAX_OWNER + 1];
    int assigned;
    int done;
    int64_t progress_total;
    int64_t load;
} OwnerAggregate;

typedef struct {
    char owner[MAX_OWNER + 1];
    int64_t score;
    int done;
    int active;
    int64_t load;
} OwnerRow;

void lines_init(Lines *lines)
{
    lines->items = NULL;
    lines->len = 0;
    lines->cap = 0;
}

void lines_free(Lines *lines)
{
    int index;
    for (index = 0; index < lines->len; ++index) {
        free(lines->items[index]);
    }
    free(lines->items);
    lines_init(lines);
}

static char *duplicate_text(const char *text)
{
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

bool lines_push(Lines *lines, const char *text)
{
    char **grown;
    char *copy;
    int capacity;
    if (lines->len >= lines->cap) {
        capacity = lines->cap == 0 ? 8 : lines->cap * 2;
        grown = (char **)realloc(lines->items, (size_t)capacity * sizeof(char *));
        if (grown == NULL) {
            return false;
        }
        lines->items = grown;
        lines->cap = capacity;
    }
    copy = duplicate_text(text);
    if (copy == NULL) {
        return false;
    }
    lines->items[lines->len] = copy;
    lines->len++;
    return true;
}

const char *met_task_line(const Task *task, char buffer[256])
{
    snprintf(buffer, 256, "TASK id=%s owner=%s priority=%d due=%d effort=%d progress=%d status=%s",
             task->id, task->owner, task->priority, task->due, task->effort,
             task->progress, dom_status(task->progress));
    return buffer;
}

static int compare_ints(const void *left_ptr, const void *right_ptr)
{
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return (left > right) - (left < right);
}

static int64_t integer_mean(const int *values, int count)
{
    int64_t total = 0;
    int index;
    if (count == 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total / count;
}

static int64_t integer_median(const int *values, int count)
{
    int middle;
    if (count == 0) return 0;
    middle = count / 2;
    if (count % 2 == 0) {
        return ((int64_t)values[middle - 1] + values[middle]) / 2;
    }
    return values[middle];
}

static int64_t percentile_nearest(const int *values, int count, int percent)
{
    int64_t rank;
    if (count == 0) return 0;
    rank = ((int64_t)percent * count + 99) / 100 - 1;
    if (rank < 0) rank = 0;
    return values[rank];
}

static int outliers_count(const int *values, int count)
{
    int q1;
    int q3;
    int spread;
    int low;
    int high;
    int index;
    int outliers = 0;
    if (count == 0) return 0;
    q1 = values[(count - 1) / 4];
    q3 = values[(3 * (count - 1)) / 4];
    spread = q3 - q1;
    low = q1 - spread;
    high = q3 + spread;
    for (index = 0; index < count; ++index) {
        if (values[index] < low || values[index] > high) ++outliers;
    }
    return outliers;
}

static int compare_rows(const void *left_ptr, const void *right_ptr)
{
    const OwnerRow *left = (const OwnerRow *)left_ptr;
    const OwnerRow *right = (const OwnerRow *)right_ptr;
    if (left->score != right->score) return left->score > right->score ? -1 : 1;
    if (left->done != right->done) return left->done > right->done ? -1 : 1;
    if (left->load != right->load) return left->load < right->load ? -1 : 1;
    return strcmp(left->owner, right->owner);
}

StatusCode met_leaderboard(const Registry *registry, int top, Lines *lines)
{
    int *progress;
    OwnerAggregate *aggregates;
    OwnerRow *rows;
    int agg_count = 0;
    int row_count = 0;
    int index;
    int other;
    int limit;
    char buffer[512];
    progress = (int *)malloc((size_t)(registry->len == 0 ? 1 : registry->len) * sizeof(int));
    aggregates = (OwnerAggregate *)calloc((size_t)(registry->len == 0 ? 1 : registry->len),
                                           sizeof(OwnerAggregate));
    rows = (OwnerRow *)malloc((size_t)(registry->len == 0 ? 1 : registry->len) * sizeof(OwnerRow));
    if (progress == NULL || aggregates == NULL || rows == NULL) {
        free(progress);
        free(aggregates);
        free(rows);
        return ST_SYNTAX;
    }
    for (index = 0; index < registry->len; ++index) {
        const Task *task = &registry->items[index];
        progress[index] = task->progress;
        for (other = 0; other < agg_count; ++other) {
            if (strcmp(aggregates[other].owner, task->owner) == 0) break;
        }
        if (other == agg_count) {
            strcpy(aggregates[agg_count].owner, task->owner);
            ++agg_count;
        }
        aggregates[other].assigned += 1;
        aggregates[other].progress_total += task->progress;
        if (task->progress == 100) aggregates[other].done += 1;
        aggregates[other].load += (int64_t)task->priority * task->effort * (100 - task->progress) / 100;
    }
    qsort(progress, (size_t)registry->len, sizeof(int), compare_ints);
    for (index = 0; index < agg_count; ++index) {
        const OwnerAggregate *aggregate = &aggregates[index];
        if (aggregate->assigned == 0) continue;
        strcpy(rows[row_count].owner, aggregate->owner);
        rows[row_count].score = aggregate->progress_total * 100 / aggregate->assigned;
        rows[row_count].done = aggregate->done;
        rows[row_count].active = aggregate->assigned - aggregate->done;
        rows[row_count].load = aggregate->load;
        ++row_count;
    }
    qsort(rows, (size_t)row_count, sizeof(OwnerRow), compare_rows);
    limit = top < row_count ? top : row_count;
    snprintf(buffer, sizeof(buffer),
             "LEADERBOARD count=%d tasks=%d pending=%d active=%d done=%d mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " outliers=%d",
             limit, registry->len, reg_count_status(registry, "PENDING"),
             reg_count_status(registry, "ACTIVE"), reg_count_status(registry, "DONE"),
             integer_mean(progress, registry->len), integer_median(progress, registry->len),
             percentile_nearest(progress, registry->len, 90),
             outliers_count(progress, registry->len));
    lines_push(lines, buffer);
    for (index = 0; index < limit; ++index) {
        snprintf(buffer, sizeof(buffer),
                 "RANK rank=%d owner=%s score=%" PRId64 " done=%d active=%d load=%" PRId64,
                 index + 1, rows[index].owner, rows[index].score,
                 rows[index].done, rows[index].active, rows[index].load);
        lines_push(lines, buffer);
    }
    free(progress);
    free(aggregates);
    free(rows);
    return ST_OK;
}
