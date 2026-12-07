#include "app.h"

static int compare_long(const void *left_ptr, const void *right_ptr) {
    long long left = *(const long long *)left_ptr;
    long long right = *(const long long *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

void summary_line(const Store *store, int low, int high, char *out, size_t cap) {
    int count = 0;
    Entry **entries = scan(store, low, high, "", &count);
    long long income = 0;
    long long expense = 0;
    long long *values = (long long *)malloc(sizeof(long long) * (size_t)(count > 0 ? count : 1));
    char (*names)[25] = (char (*)[25])malloc(sizeof(char) * 25 * (size_t)(count > 0 ? count : 1));
    long long *totals = (long long *)calloc((size_t)(count > 0 ? count : 1), sizeof(long long));
    int value_count = 0;
    int category_count = 0;
    for (int index = 0; index < count; ++index) {
        Entry *entry = entries[index];
        if (strcmp(entry->kind, "INCOME") == 0) {
            income += entry->amount;
            continue;
        }
        expense += entry->amount;
        values[value_count] = entry->amount;
        value_count += 1;
        int found = -1;
        for (int pos = 0; pos < category_count; ++pos) {
            if (strcmp(names[pos], entry->category) == 0) {
                found = pos;
                break;
            }
        }
        if (found < 0) {
            found = category_count;
            snprintf(names[found], 25, "%s", entry->category);
            category_count += 1;
        }
        totals[found] += entry->amount;
    }
    long long net = income - expense;
    long long average = 0;
    if (value_count > 0) {
        average = expense / value_count;
    }
    long long median = 0;
    if (value_count > 0) {
        qsort(values, (size_t)value_count, sizeof(long long), compare_long);
        int middle = value_count / 2;
        if (value_count % 2 == 1) {
            median = values[middle];
        } else {
            median = (values[middle - 1] + values[middle]) / 2;
        }
    }
    const char *top = "NONE";
    long long best = -1;
    for (int index = 0; index < category_count; ++index) {
        if (totals[index] > best || (totals[index] == best && strcmp(names[index], top) < 0)) {
            best = totals[index];
            top = names[index];
        }
    }
    snprintf(out, cap, "SUMMARY income=%lld expense=%lld net=%lld count=%d avg_expense=%lld median_expense=%lld top_category=%s",
        income, expense, net, count, average, median, top);
    free(totals);
    free(names);
    free(values);
    free(entries);
}
