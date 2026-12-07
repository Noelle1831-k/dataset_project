#include "app.h"

static int matches(const Filter *item, const char *category, const char *tag,
                   int low, int high) {
    if (strcmp(category, "*") != 0 && strcmp(item->category, category) != 0) {
        return 0;
    }
    if (strcmp(tag, "*") != 0) {
        int found = 0;
        for (int idx = 0; idx < item->tag_count; idx += 1) {
            if (strcmp(item->tags[idx], tag) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return low <= item->strength && item->strength <= high;
}

void format_filter(const Filter *item, char *out, int size) {
    char tag_text[128];
    join_tags(item->tags, item->tag_count, tag_text, (int)sizeof(tag_text));
    snprintf(out, (size_t)size, "FILTER %d %s %s %s %d %d %d",
             item->id, item->name, item->category, tag_text,
             item->strength, item->favorite, filter_score(item));
}

void query_list(Store *store, const char *category, const char *tag,
                int low, int high) {
    const Filter *chosen[MAX_FILTERS];
    int count = 0;
    for (int idx = 0; idx < store->count; idx += 1) {
        if (matches(&store->items[idx], category, tag, low, high)) {
            chosen[count] = &store->items[idx];
            count += 1;
        }
    }
    for (int left = 0; left < count; left += 1) {
        for (int right = left + 1; right < count; right += 1) {
            if (chosen[right]->id < chosen[left]->id) {
                const Filter *swap = chosen[left];
                chosen[left] = chosen[right];
                chosen[right] = swap;
            }
        }
    }
    printf("COUNT %d\n", count);
    for (int idx = 0; idx < count; idx += 1) {
        char row[256];
        format_filter(chosen[idx], row, (int)sizeof(row));
        printf("%s\n", row);
    }
}

int query_get(Store *store, int fid) {
    for (int idx = 0; idx < store->count; idx += 1) {
        if (store->items[idx].id == fid) {
            char row[256];
            format_filter(&store->items[idx], row, (int)sizeof(row));
            printf("%s\n", row);
            return 1;
        }
    }
    return 0;
}
