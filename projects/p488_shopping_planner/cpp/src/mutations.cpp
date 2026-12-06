#include "app.hpp"

void handleListAdd(const vector<string> &tokens) {
    if (tokens.size() != 4) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int listId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    if (!validWord(tokens[2], 24)) {
        printf("ERR NAME\n");
        return;
    }
    int capacity = requireCapacity(tokens[3], ok);
    if (!ok) {
        return;
    }
    if (findList(listId) != NULL) {
        printf("ERR LIST_EXISTS\n");
        return;
    }
    if ((int)lists.size() >= MAX_LISTS) {
        printf("ERR CAPACITY\n");
        return;
    }
    addList(listId, tokens[2], capacity);
    pushListAdd(listId);
    printf("OK LIST %d %d\n", listId, capacity);
}

void handleItemAdd(const vector<string> &tokens) {
    if (tokens.size() != 9) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int itemId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    int listId = requireInt(tokens[2], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    if (!validWord(tokens[3], 24)) {
        printf("ERR NAME\n");
        return;
    }
    if (!validWord(tokens[4], 16)) {
        printf("ERR NAME\n");
        return;
    }
    int qty = requireInt(tokens[5], 1, 999, ok);
    if (!ok) {
        return;
    }
    long long price = requireInt(tokens[6], 0, 100000000, ok);
    if (!ok) {
        return;
    }
    int zone = requireZone(tokens[7], ok);
    if (!ok) {
        return;
    }
    int priority = requirePriority(tokens[8], ok);
    if (!ok) {
        return;
    }
    ShoppingList *target = findList(listId);
    if (target == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    if (findItem(itemId) != NULL) {
        printf("ERR ITEM_EXISTS\n");
        return;
    }
    if (countInList(listId) >= target->capacity) {
        printf("ERR CAPACITY\n");
        return;
    }
    Item item;
    item.id = itemId;
    item.list_id = listId;
    item.name = tokens[3];
    item.category = tokens[4];
    item.qty = qty;
    item.price = price;
    item.zone = zone;
    item.priority = priority;
    item.done = 0;
    addItem(item);
    pushItemAdd(itemId);
    printf("OK ITEM %d %d\n", itemId, listId);
}

void handleItemUpdate(const vector<string> &tokens) {
    if (tokens.size() != 5) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int itemId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    int qty = requireInt(tokens[2], 1, 999, ok);
    if (!ok) {
        return;
    }
    long long price = requireInt(tokens[3], 0, 100000000, ok);
    if (!ok) {
        return;
    }
    int priority = requirePriority(tokens[4], ok);
    if (!ok) {
        return;
    }
    Item *item = findItem(itemId);
    if (item == NULL) {
        printf("ERR NO_ITEM\n");
        return;
    }
    pushItemUpdate(*item);
    item->qty = qty;
    item->price = price;
    item->priority = priority;
    printf("OK UPDATE %d %d %lld %d\n", itemId, qty, price, priority);
}

void handleItemRemove(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int itemId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    Item *item = findItem(itemId);
    if (item == NULL) {
        printf("ERR NO_ITEM\n");
        return;
    }
    pushItemRemove(*item);
    removeItemById(itemId);
    printf("OK REMOVE %d\n", itemId);
}

void handleCheck(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        printf("ERR ARG\n");
        return;
    }
    bool ok = false;
    int itemId = requireInt(tokens[1], 1, 1000000, ok);
    if (!ok) {
        return;
    }
    Item *item = findItem(itemId);
    if (item == NULL) {
        printf("ERR NO_ITEM\n");
        return;
    }
    if (item->done == 1) {
        printf("ERR ALREADY_DONE\n");
        return;
    }
    item->done = 1;
    pushCheck(itemId);
    printf("OK CHECK %d\n", itemId);
}
