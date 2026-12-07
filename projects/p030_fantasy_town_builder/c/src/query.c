#include "app.h"

static int compare_query_rows(const void *left, const void *right) {
    const QueryRow *a = (const QueryRow *)left;
    const QueryRow *b = (const QueryRow *)right;
    return a->id - b->id;
}

int query_rows(const Town *town, const char *type_filter, int min_level,
               QueryRow *rows, int capacity) {
    int count = 0;
    int index = 0;
    while (index < town->count && count < capacity) {
        const Building *item = &town->buildings[index];
        if (type_filter[0] != 'A' || strcmp(type_filter, "ALL") != 0) {
            if (strcmp(type_filter, type_name(item->type)) != 0) {
                index += 1;
                continue;
            }
        }
        if (item->level < min_level) {
            index += 1;
            continue;
        }
        rows[count].id = item->id;
        rows[count].type = item->type;
        rows[count].slot = item->slot;
        rows[count].level = item->level;
        rows[count].score = ranking_score(town, item);
        count += 1;
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(QueryRow), compare_query_rows);
    return count;
}
