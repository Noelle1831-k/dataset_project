#include "app.h"

int collect_expenses(const Store *store, const char *category, bool match_all,
                     int start, int end, Expense *output, int capacity) {
    int count = 0;
    int index = 0;
    while (index < store->expense_count) {
        const Expense *expense = &store->expenses[index];
        index += 1;
        if (expense->day < start || expense->day > end) {
            continue;
        }
        if (!match_all && strcmp(expense->category, category) != 0) {
            continue;
        }
        if (count < capacity) {
            output[count] = *expense;
            count += 1;
        }
    }
    return count;
}

static int query_compare(const void *left_ptr, const void *right_ptr) {
    const Expense *left = (const Expense *)left_ptr;
    const Expense *right = (const Expense *)right_ptr;
    if (left->day != right->day) {
        return left->day < right->day ? -1 : 1;
    }
    if (left->amount != right->amount) {
        return left->amount > right->amount ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

void print_expense(const Expense *expense) {
    printf("EXP %d %s %lld %d\n", expense->id, expense->category,
           expense->amount, expense->day);
}

void cmd_query(const Store *store, const Command *command) {
    Expense ordered[EP_MAX_ITEMS];
    bool match_all = strcmp(command->category, "ALL") == 0;
    int count = collect_expenses(store, command->category, match_all,
                                 command->start, command->end,
                                 ordered, EP_MAX_ITEMS);
    qsort(ordered, (size_t)count, sizeof(Expense), query_compare);
    printf("OK %d\n", count);
    for (int index = 0; index < count; index += 1) {
        print_expense(&ordered[index]);
    }
}
