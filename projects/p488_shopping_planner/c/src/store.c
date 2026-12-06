#include "app.h"

ShoppingList g_lists[MAX_LISTS];
int g_list_count = 0;
Item g_items[MAX_ITEMS];
int g_item_count = 0;

void reset_store(void) {
    g_list_count = 0;
    g_item_count = 0;
}

ShoppingList *find_list(int list_id) {
    int pos = 0;
    for (pos = 0; pos < g_list_count; ++pos) {
        if (g_lists[pos].id == list_id) {
            return &g_lists[pos];
        }
    }
    return NULL;
}

Item *find_item(int item_id) {
    int pos = 0;
    for (pos = 0; pos < g_item_count; ++pos) {
        if (g_items[pos].id == item_id) {
            return &g_items[pos];
        }
    }
    return NULL;
}

int list_index(int list_id) {
    int pos = 0;
    for (pos = 0; pos < g_list_count; ++pos) {
        if (g_lists[pos].id == list_id) {
            return pos;
        }
    }
    return -1;
}

int item_index(int item_id) {
    int pos = 0;
    for (pos = 0; pos < g_item_count; ++pos) {
        if (g_items[pos].id == item_id) {
            return pos;
        }
    }
    return -1;
}

int add_list(int list_id, const char *name, int capacity) {
    ShoppingList *entry = NULL;
    if (g_list_count >= MAX_LISTS || find_list(list_id) != NULL) {
        return 0;
    }
    entry = &g_lists[g_list_count];
    memset(entry, 0, sizeof(ShoppingList));
    entry->id = list_id;
    strcpy(entry->name, name);
    entry->capacity = capacity;
    g_list_count += 1;
    return 1;
}

int add_item(const Item *record) {
    if (g_item_count >= MAX_ITEMS || find_item(record->id) != NULL) {
        return 0;
    }
    g_items[g_item_count] = *record;
    g_item_count += 1;
    return 1;
}

int remove_item(int item_id) {
    int pos = item_index(item_id);
    int shift = 0;
    if (pos < 0) {
        return 0;
    }
    for (shift = pos; shift + 1 < g_item_count; ++shift) {
        g_items[shift] = g_items[shift + 1];
    }
    g_item_count -= 1;
    return 1;
}

int remove_list(int list_id) {
    int pos = list_index(list_id);
    int shift = 0;
    if (pos < 0) {
        return 0;
    }
    for (shift = pos; shift + 1 < g_list_count; ++shift) {
        g_lists[shift] = g_lists[shift + 1];
    }
    g_list_count -= 1;
    for (pos = 0; pos < g_item_count;) {
        if (g_items[pos].list_id == list_id) {
            for (shift = pos; shift + 1 < g_item_count; ++shift) {
                g_items[shift] = g_items[shift + 1];
            }
            g_item_count -= 1;
        } else {
            pos += 1;
        }
    }
    return 1;
}

int count_in_list(int list_id) {
    int pos = 0;
    int total = 0;
    for (pos = 0; pos < g_item_count; ++pos) {
        if (g_items[pos].list_id == list_id) {
            total += 1;
        }
    }
    return total;
}

int collect_items(int list_id, Item *out, int max_out) {
    int pos = 0;
    int count = 0;
    for (pos = 0; pos < g_item_count; ++pos) {
        if (g_items[pos].list_id != list_id) {
            continue;
        }
        if (count < max_out) {
            out[count] = g_items[pos];
            count += 1;
        }
    }
    return count;
}
