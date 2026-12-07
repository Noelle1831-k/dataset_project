#include "common.h"
#include <stdarg.h>

typedef struct {
    char category[21];
    int64_t amount;
    size_t count;
} CategoryStat;

typedef struct {
    int64_t income;
    int64_t expenses;
    int64_t remaining;
    int64_t savings;
    int64_t goal;
    int64_t progress;
    int64_t utilization;
    const char *status;
    CategoryStat *categories;
    size_t category_count;
    size_t category_capacity;
} MetricSummary;

void lb_init(LineBuffer *buffer) {
    buffer->lines = NULL;
    buffer->count = 0;
    buffer->capacity = 0;
}

void lb_free(LineBuffer *buffer) {
    for (size_t index = 0; index < buffer->count; index++) free(buffer->lines[index]);
    free(buffer->lines);
    lb_init(buffer);
}

StatusCode lb_push(LineBuffer *buffer, const char *format, ...) {
    va_list args;
    va_list copy;
    va_start(args, format);
    va_copy(copy, args);
    int needed = vsnprintf(NULL, 0, format, copy);
    va_end(copy);
    if (needed < 0) {
        va_end(args);
        return ST_INTERNAL;
    }
    char *line = malloc((size_t)needed + 1);
    if (line == NULL) {
        va_end(args);
        return ST_INTERNAL;
    }
    vsnprintf(line, (size_t)needed + 1, format, args);
    va_end(args);
    if (buffer->count == buffer->capacity) {
        size_t capacity = buffer->capacity == 0 ? 4 : buffer->capacity * 2;
        char **grown = realloc(buffer->lines, capacity * sizeof(char *));
        if (grown == NULL) {
            free(line);
            return ST_INTERNAL;
        }
        buffer->lines = grown;
        buffer->capacity = capacity;
    }
    buffer->lines[buffer->count++] = line;
    return ST_OK;
}

static void summary_add_category(MetricSummary *summary, const char *category, int64_t amount) {
    for (size_t index = 0; index < summary->category_count; index++) {
        if (strcmp(summary->categories[index].category, category) == 0) {
            summary->categories[index].amount += amount;
            summary->categories[index].count++;
            return;
        }
    }
    if (summary->category_count == summary->category_capacity) {
        size_t capacity = summary->category_capacity == 0 ? 2 : summary->category_capacity * 2;
        CategoryStat *grown = realloc(summary->categories, capacity * sizeof(CategoryStat));
        if (grown == NULL) exit(1);
        summary->categories = grown;
        summary->category_capacity = capacity;
    }
    CategoryStat *entry = &summary->categories[summary->category_count++];
    strcpy(entry->category, category);
    entry->amount = amount;
    entry->count = 1;
}

static void summarize(const Plan *plan, MetricSummary *summary) {
    summary->income = plan->income;
    summary->expenses = 0;
    summary->goal = plan->goal;
    summary->categories = NULL;
    summary->category_count = 0;
    summary->category_capacity = 0;
    for (size_t index = 0; index < plan->record_count; index++) {
        const Transaction *entry = &plan->records[index];
        if (strcmp(entry->kind, "income") == 0) {
            summary->income += entry->amount;
        } else if (strcmp(entry->kind, "expense") == 0) {
            summary->expenses += entry->amount;
            summary_add_category(summary, entry->category, entry->amount);
        }
    }
    summary->remaining = summary->income - summary->expenses;
    summary->savings = dom_savings_credit(summary->remaining, plan->goal);
    summary->progress = plan->goal == 0 ? 10000
                                        : (summary->savings * 10000) / plan->goal;
    summary->utilization = summary->income > 0
                               ? (summary->expenses * 10000) / summary->income
                               : 0;
    summary->status = dom_status(summary->income, summary->expenses,
                                 plan->goal, summary->savings);
}

static int compare_category(const void *left, const void *right) {
    const CategoryStat *a = (const CategoryStat *)left;
    const CategoryStat *b = (const CategoryStat *)right;
    return strcmp(a->category, b->category);
}

int64_t met_metric(const Plan *plan, const char *metric) {
    MetricSummary summary;
    summarize(plan, &summary);
    int64_t value = summary.remaining;
    if (strcmp(metric, "expenses") == 0) value = summary.expenses;
    if (strcmp(metric, "savings") == 0) value = summary.savings;
    if (strcmp(metric, "utilization") == 0) value = summary.utilization;
    free(summary.categories);
    return value;
}

StatusCode met_report(const Plan *plan, LineBuffer *out) {
    MetricSummary summary;
    summarize(plan, &summary);
    if (summary.category_count > 1) {
        qsort(summary.categories, summary.category_count, sizeof(CategoryStat), compare_category);
    }
    StatusCode status = lb_push(
        out,
        "REPORT id=%s income=%" PRId64 " expenses=%" PRId64 " remaining=%" PRId64
        " savings=%" PRId64 " goal=%" PRId64 " progress_bp=%" PRId64
        " utilization_bp=%" PRId64 " status=%s txns=%zu",
        plan->id, summary.income, summary.expenses, summary.remaining,
        summary.savings, summary.goal, summary.progress, summary.utilization,
        summary.status, plan->record_count);
    for (size_t index = 0; status == ST_OK && index < summary.category_count; index++) {
        CategoryStat *category = &summary.categories[index];
        status = lb_push(
            out,
            "CATEGORY id=%s category=%s expenses=%" PRId64 " count=%zu",
            plan->id, category->category, category->amount, category->count);
    }
    free(summary.categories);
    return status;
}
