#include "app.h"

static void print_row(const Entry *e) {
    printf("ENTRY %s %s %d %s %d %d %d\n",
           e->eid, e->kind, e->amount, e->cat, e->goal, e->prio,
           entry_balance(e));
}

static int select_kind(Store *st, const char *kind, Entry *out, int cap) {
    Entry sorted[MAX_ENTRIES];
    int total = store_sorted(st, sorted, MAX_ENTRIES);
    int n = 0;
    int i = 0;
    while (i < total && n < cap) {
        if (strcmp(kind, "ALL") == 0 || strcmp(sorted[i].kind, kind) == 0) {
            entry_copy(&out[n], &sorted[i]);
            n += 1;
        }
        i += 1;
    }
    return n;
}

static void list_category(Store *st, const char *cat) {
    Entry rows[MAX_ENTRIES];
    int n = store_by_category(st, cat, rows, MAX_ENTRIES);
    int i = 0;
    while (i < n) {
        print_row(&rows[i]);
        i += 1;
    }
    printf("SUBCAT %s %d\n", cat, n);
}

void cmd_list(Store *st, const Tokens *t) {
    if (t->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    char selector[MAX_NAME];
    const char *code = parse_selector_tok(t->tok[1], selector);
    if (code != NULL) {
        char cat[MAX_NAME];
        const char *catCode = parse_cat_tok(t->tok[1], cat);
        if (catCode != NULL) {
            printf("ERR %s\n", catCode);
            return;
        }
        list_category(st, cat);
        return;
    }
    Entry rows[MAX_ENTRIES];
    int n = select_kind(st, selector, rows, MAX_ENTRIES);
    int i = 0;
    while (i < n) {
        print_row(&rows[i]);
        i += 1;
    }
    printf("TOTAL %d\n", n);
}
