#include "app.h"

typedef struct {
    char id[ID_MAX + 1];
    int score;
    char name[NAME_MAX + 1];
} RankRow;

int color_distance(int hue) {
    int delta = hue - 210;
    if (delta < 0) {
        delta = -delta;
    }
    if (delta > 180) {
        delta = 360 - delta;
    }
    return delta;
}

int score_of(const Item *item) {
    int hue_part = (180 - color_distance(item->hue)) * 20;
    int sat_part = 1000 - abs(item->sat - 650);
    int bri_part = 1000 - abs(item->bri - 550);
    int total = hue_part + sat_part + bri_part;
    if (total < 0) {
        return 0;
    }
    return total;
}

int validate_limit(const char *token, int *out) {
    long long value = 0;
    if (!parse_int_strict(token, &value)) {
        return 0;
    }
    if (!in_range(value, 1, 100)) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void rank_items(Store *store, int limit, Output *out) {
    char ids[MAX_ITEMS][ID_MAX + 1];
    RankRow rows[MAX_ITEMS];
    int total = sorted_ids(store, ids);
    int built = 0;
    int i = 0;
    while (i < total) {
        Item *item = store_get(store, ids[i]);
        if (item != NULL) {
            RankRow row;
            memset(&row, 0, sizeof(row));
            strcpy(row.id, item->id);
            row.score = score_of(item);
            strcpy(row.name, item->name);
            rows[built] = row;
            built += 1;
        }
        i += 1;
    }
    if (built > 1) {
        qsort(rows, (size_t)built, sizeof(RankRow), compare_rows);
    }
    int kept = built < limit ? built : limit;
    out_push(out, "RESULT %d", kept);
    int position = 0;
    while (position < kept) {
        out_push(out, "RANK %d %s %d %s", position + 1, rows[position].id,
                 rows[position].score, rows[position].name);
        position += 1;
    }
}
