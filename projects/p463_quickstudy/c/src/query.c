#include "app.h"

static void lower_copy(char *destination, size_t size, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        destination[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    destination[index] = '\0';
}

bool query_matches(const Item *record, const char *needle) {
    char title[121];
    char category[31];
    lower_copy(title, sizeof(title), record->title);
    lower_copy(category, sizeof(category), record->category);
    if (strstr(title, needle) != NULL) {
        return true;
    }
    return strstr(category, needle) != NULL;
}

static int compare_item_pointers(const void *left, const void *right) {
    const Item *left_item = *(const Item * const *)left;
    const Item *right_item = *(const Item * const *)right;
    return strcmp(left_item->id, right_item->id);
}

void query_search(const char *payload) {
    char buffer[768];
    snprintf(buffer, sizeof(buffer), "%s", payload);
    char *keyword = qs_trim(buffer);
    if (keyword[0] == '\0') {
        printf("ERR SYNTAX\n");
        return;
    }
    char needle[768];
    lower_copy(needle, sizeof(needle), keyword);
    Item *found[MAX_ITEMS];
    int count = 0;
    for (size_t index = 0; index < g_store.count; index += 1) {
        if (query_matches(&g_store.items[index], needle)) {
            found[count] = &g_store.items[index];
            count += 1;
        }
    }
    qsort(found, (size_t)count, sizeof(Item *), compare_item_pointers);
    printf("RESULTS %d\n", count);
    for (int index = 0; index < count; index += 1) {
        const Item *record = found[index];
        printf("S %s|%s|%s|%d|%d\n", record->id, record->title, record->category,
               record->minutes, record->rating);
    }
}
