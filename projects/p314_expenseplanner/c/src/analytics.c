#include "app.h"

typedef struct {
    char category[EP_CATEGORY_MAX];
    long long total;
    int count;
    long long limit;
    bool over;
} CategoryStat;

static int median_compare(const void *left_ptr, const void *right_ptr) {
    const Expense *left = (const Expense *)left_ptr;
    const Expense *right = (const Expense *)right_ptr;
    if (left->amount != right->amount) {
        return left->amount < right->amount ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

static int category_compare(const void *left_ptr, const void *right_ptr) {
    const CategoryStat *left = (const CategoryStat *)left_ptr;
    const CategoryStat *right = (const CategoryStat *)right_ptr;
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    return strcmp(left->category, right->category);
}

void cmd_report(const Store *store, const Command *command) {
    Expense expenses[EP_MAX_ITEMS];
    int count = collect_expenses(store, "ALL", true, command->start,
                                 command->end, expenses, EP_MAX_ITEMS);
    long long total = 0;
    long long maximum = 0;
    for (int index = 0; index < count; index += 1) {
        total += expenses[index].amount;
        if (expenses[index].amount > maximum) {
            maximum = expenses[index].amount;
        }
    }
    long long average = count > 0 ? total / count : 0;
    long long median = 0;
    if (count > 0) {
        Expense ordered[EP_MAX_ITEMS];
        memcpy(ordered, expenses, (size_t)count * sizeof(Expense));
        qsort(ordered, (size_t)count, sizeof(Expense), median_compare);
        if (count % 2 == 1) {
            median = ordered[count / 2].amount;
        } else {
            median = (ordered[count / 2 - 1].amount +
                      ordered[count / 2].amount) / 2;
        }
    }
    CategoryStat categories[EP_MAX_CATEGORIES];
    int category_count = 0;
    int over_budget = 0;
    for (int index = 0; index < count; index += 1) {
        int found = -1;
        for (int scan = 0; scan < category_count; scan += 1) {
            if (strcmp(categories[scan].category,
                       expenses[index].category) == 0) {
                found = scan;
                break;
            }
        }
        if (found < 0 && category_count < EP_MAX_CATEGORIES) {
            found = category_count;
            strcpy(categories[found].category, expenses[index].category);
            categories[found].total = 0;
            categories[found].count = 0;
            categories[found].limit = -1;
            categories[found].over = false;
            category_count += 1;
        }
        if (found >= 0) {
            categories[found].total += expenses[index].amount;
            categories[found].count += 1;
        }
    }
    for (int index = 0; index < category_count; index += 1) {
        categories[index].limit = store_get_budget(store, categories[index].category);
        if (categories[index].limit >= 0 &&
            categories[index].total > categories[index].limit) {
            categories[index].over = true;
            over_budget += 1;
        }
    }
    qsort(categories, (size_t)category_count, sizeof(CategoryStat),
          category_compare);
    printf("REPORT %d %lld %lld %lld %lld %d %d\n", count, total, average,
           median, maximum, over_budget, category_count);
    for (int index = 0; index < category_count; index += 1) {
        printf("CAT %s %lld %d %lld %s\n", categories[index].category,
               categories[index].total, categories[index].count,
               categories[index].limit, categories[index].over ? "OVER" : "OK");
    }
}
