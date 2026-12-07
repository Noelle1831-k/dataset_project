#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

StatusCode reg_add_user(Registry *registry, const Subscriber *user) {
    if (registry->user_count >= MAX_USERS) {
        return ST_LIMIT;
    }
    for (int index = 0; index < registry->user_count; index++) {
        if (strcmp(registry->users[index].uid, user->uid) == 0) {
            return ST_EXISTS;
        }
    }
    registry->users[registry->user_count] = *user;
    registry->user_count++;
    return ST_OK;
}

Subscriber *reg_get_user(Registry *registry, const char *uid) {
    for (int index = 0; index < registry->user_count; index++) {
        if (strcmp(registry->users[index].uid, uid) == 0) {
            return &registry->users[index];
        }
    }
    return NULL;
}

int reg_find_item(const Registry *registry, const char *item_id) {
    for (int index = 0; index < registry->item_count; index++) {
        if (strcmp(registry->items[index].item_id, item_id) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_add_item(Registry *registry, const MenuItem *item) {
    if (registry->item_count >= MAX_ITEMS) {
        return ST_LIMIT;
    }
    if (reg_find_item(registry, item->item_id) >= 0) {
        return ST_EXISTS;
    }
    registry->items[registry->item_count] = *item;
    registry->item_count++;
    return ST_OK;
}

MenuItem *reg_get_item(Registry *registry, int index) {
    if (index < 0 || index >= registry->item_count) {
        return NULL;
    }
    return &registry->items[index];
}

void reg_basket(const Registry *registry, const Subscriber *user, int64_t *meals, int64_t *subtotal) {
    dom_basket(user, registry->items, registry->item_count, meals, subtotal);
}
