#include "app.h"

static int top_compare(const void *left_ptr, const void *right_ptr) {
    const Expense *left = (const Expense *)left_ptr;
    const Expense *right = (const Expense *)right_ptr;
    if (left->amount != right->amount) {
        return left->amount > right->amount ? -1 : 1;
    }
    if (left->day != right->day) {
        return left->day < right->day ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

void cmd_top(const Store *store, const Command *command) {
    Expense ordered[EP_MAX_ITEMS];
    int count = collect_expenses(store, "ALL", true, command->start,
                                 command->end, ordered, EP_MAX_ITEMS);
    qsort(ordered, (size_t)count, sizeof(Expense), top_compare);
    int limit = command->k;
    if (limit > count) {
        limit = count;
    }
    printf("TOP %d\n", limit);
    int index = 0;
    while (index < limit) {
        print_expense(&ordered[index]);
        index += 1;
    }
}
