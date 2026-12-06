#include "app.hpp"

vector<ShoppingList> lists;
vector<Item> items;

void resetStore() {
    lists.clear();
    items.clear();
}

ShoppingList *findList(int listId) {
    for (size_t pos = 0; pos < lists.size(); ++pos) {
        if (lists[pos].id == listId) {
            return &lists[pos];
        }
    }
    return NULL;
}

Item *findItem(int itemId) {
    for (size_t pos = 0; pos < items.size(); ++pos) {
        if (items[pos].id == itemId) {
            return &items[pos];
        }
    }
    return NULL;
}

int listIndex(int listId) {
    for (size_t pos = 0; pos < lists.size(); ++pos) {
        if (lists[pos].id == listId) {
            return (int)pos;
        }
    }
    return -1;
}

int itemIndex(int itemId) {
    for (size_t pos = 0; pos < items.size(); ++pos) {
        if (items[pos].id == itemId) {
            return (int)pos;
        }
    }
    return -1;
}

bool addList(int listId, const string &name, int capacity) {
    if ((int)lists.size() >= MAX_LISTS || findList(listId) != NULL) {
        return false;
    }
    ShoppingList entry;
    entry.id = listId;
    entry.name = name;
    entry.capacity = capacity;
    lists.push_back(entry);
    return true;
}

bool addItem(const Item &record) {
    if ((int)items.size() >= MAX_ITEMS || findItem(record.id) != NULL) {
        return false;
    }
    items.push_back(record);
    return true;
}

bool removeItemById(int itemId) {
    int pos = itemIndex(itemId);
    if (pos < 0) {
        return false;
    }
    items.erase(items.begin() + pos);
    return true;
}

bool removeListById(int listId) {
    int pos = listIndex(listId);
    if (pos < 0) {
        return false;
    }
    lists.erase(lists.begin() + pos);
    vector<Item> keep;
    for (size_t idx = 0; idx < items.size(); ++idx) {
        if (items[idx].list_id != listId) {
            keep.push_back(items[idx]);
        }
    }
    items.clear();
    for (size_t idx = 0; idx < keep.size(); ++idx) {
        items.push_back(keep[idx]);
    }
    return true;
}

int countInList(int listId) {
    int total = 0;
    for (size_t pos = 0; pos < items.size(); ++pos) {
        if (items[pos].list_id == listId) {
            total += 1;
        }
    }
    return total;
}

vector<Item> itemsOfList(int listId) {
    vector<Item> picked;
    for (size_t pos = 0; pos < items.size(); ++pos) {
        if (items[pos].list_id == listId) {
            picked.push_back(items[pos]);
        }
    }
    return picked;
}
