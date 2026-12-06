#include "app.h"

void cmd_list_category(const LedgerStore *eng, const char *cat) {
    bool found = false;
    for (size_t i = 0; i < eng->exp_len; i++) {
        const Expense *e = &eng->expenses[i];
        if (e->active && strcmp(e->category, cat) == 0) {
            printf("ITEM %" PRId64 " %" PRId64 " %s\n", e->id, e->cents, e->label);
            found = true;
        }
    }
    if (!found) {
        puts("EMPTY");
    }
}

void cmd_query_range(const LedgerStore *eng, int64_t lo, int64_t hi) {
    int64_t count = 0;
    int64_t total = 0;
    int64_t lo_seen = 0;
    int64_t hi_seen = 0;
    for (size_t i = 0; i < eng->exp_len; i++) {
        const Expense *e = &eng->expenses[i];
        if (!e->active) {
            continue;
        }
        if (e->cents >= lo && e->cents <= hi) {
            if (count == 0) {
                lo_seen = e->cents;
                hi_seen = e->cents;
            } else {
                if (e->cents < lo_seen) {
                    lo_seen = e->cents;
                }
                if (e->cents > hi_seen) {
                    hi_seen = e->cents;
                }
            }
            count += 1;
            total += e->cents;
        }
    }
    printf("RANGE %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 "\n", count, total, lo_seen, hi_seen);
}
