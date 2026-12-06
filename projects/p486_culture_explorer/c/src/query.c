#include "app.h"

static bool matches(const Item *rec, const char *medium, const char *culture) {
    if (!is_star(medium) && strcmp(rec->medium, medium) != 0) {
        return false;
    }
    if (!is_star(culture) && strcmp(rec->culture, culture) != 0) {
        return false;
    }
    return true;
}

void query_list(Store *st, const char *medium, const char *culture) {
    Item *rows[MAX_ITEMS];
    Item *selected[MAX_ITEMS];
    int n = store_sorted(st, rows, MAX_ITEMS);
    int count = 0;
    for (int i = 0; i < n; i += 1) {
        if (matches(rows[i], medium, culture)) {
            selected[count] = rows[i];
            count += 1;
        }
    }
    printf("LIST %d\n", count);
    for (int i = 0; i < count; i += 1) {
        const Item *rec = selected[i];
        printf("ROW %s %s %s %d %d\n", rec->id, rec->medium, rec->culture, rec->year, rec->score);
    }
}
