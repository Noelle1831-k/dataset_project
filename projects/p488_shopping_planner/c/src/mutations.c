#include "app.h"

void handle_list_add(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int list_id = 0;
    int capacity = 0;
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    list_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    if (!valid_word(tokens[2], NAME_MAX)) {
        printf("ERR NAME\n");
        return;
    }
    capacity = require_capacity(tokens[3], &ok);
    if (!ok) {
        return;
    }
    if (find_list(list_id) != NULL) {
        printf("ERR LIST_EXISTS\n");
        return;
    }
    if (g_list_count >= MAX_LISTS) {
        printf("ERR CAPACITY\n");
        return;
    }
    add_list(list_id, tokens[2], capacity);
    push_list_add(list_id);
    printf("OK LIST %d %d\n", list_id, capacity);
}

void handle_item_add(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int item_id = 0;
    int list_id = 0;
    int qty = 0;
    long long price = 0;
    int zone = 0;
    int priority = 0;
    ShoppingList *target = NULL;
    Item item;
    if (count != 9) {
        printf("ERR ARG\n");
        return;
    }
    item_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    list_id = require_int(tokens[2], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    if (!valid_word(tokens[3], NAME_MAX)) {
        printf("ERR NAME\n");
        return;
    }
    if (!valid_word(tokens[4], CATEGORY_MAX)) {
        printf("ERR NAME\n");
        return;
    }
    qty = require_int(tokens[5], 1, 999, &ok);
    if (!ok) {
        return;
    }
    price = require_int(tokens[6], 0, 100000000, &ok);
    if (!ok) {
        return;
    }
    zone = require_zone(tokens[7], &ok);
    if (!ok) {
        return;
    }
    priority = require_priority(tokens[8], &ok);
    if (!ok) {
        return;
    }
    target = find_list(list_id);
    if (target == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    if (find_item(item_id) != NULL) {
        printf("ERR ITEM_EXISTS\n");
        return;
    }
    if (count_in_list(list_id) >= target->capacity) {
        printf("ERR CAPACITY\n");
        return;
    }
    memset(&item, 0, sizeof(Item));
    item.id = item_id;
    item.list_id = list_id;
    strcpy(item.name, tokens[3]);
    strcpy(item.category, tokens[4]);
    item.qty = qty;
    item.price = price;
    item.zone = zone;
    item.priority = priority;
    item.done = 0;
    add_item(&item);
    push_item_add(item_id);
    printf("OK ITEM %d %d\n", item_id, list_id);
}

void handle_item_update(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int item_id = 0;
    int qty = 0;
    long long price = 0;
    int priority = 0;
    Item *item = NULL;
    if (count != 5) {
        printf("ERR ARG\n");
        return;
    }
    item_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    qty = require_int(tokens[2], 1, 999, &ok);
    if (!ok) {
        return;
    }
    price = require_int(tokens[3], 0, 100000000, &ok);
    if (!ok) {
        return;
    }
    priority = require_priority(tokens[4], &ok);
    if (!ok) {
        return;
    }
    item = find_item(item_id);
    if (item == NULL) {
        printf("ERR NO_ITEM\n");
        return;
    }
    push_item_update(item);
    item->qty = qty;
    item->price = price;
    item->priority = priority;
    printf("OK UPDATE %d %d %lld %d\n", item_id, qty, price, priority);
}

void handle_item_remove(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int item_id = 0;
    Item *item = NULL;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    item_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    item = find_item(item_id);
    if (item == NULL) {
        printf("ERR NO_ITEM\n");
        return;
    }
    push_item_remove(item);
    remove_item(item_id);
    printf("OK REMOVE %d\n", item_id);
}

void handle_check(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int item_id = 0;
    Item *item = NULL;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    item_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    item = find_item(item_id);
    if (item == NULL) {
        printf("ERR NO_ITEM\n");
        return;
    }
    if (item->done == 1) {
        printf("ERR ALREADY_DONE\n");
        return;
    }
    item->done = 1;
    push_check(item_id);
    printf("OK CHECK %d\n", item_id);
}
