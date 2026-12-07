#include "common.h"

const char *dom_status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_ARG: return "ARG";
        case ST_PLAN: return "PLAN";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_LIMIT: return "LIMIT";
        case ST_BUDGET: return "BUDGET";
        default: return "OK";
    }
}

const char *dom_plan_name(Plan plan) {
    if (plan == PLAN_BASIC) return "BASIC";
    if (plan == PLAN_PLUS) return "PLUS";
    return "FAMILY";
}

int64_t dom_plan_capacity(Plan plan) {
    if (plan == PLAN_BASIC) return 2;
    if (plan == PLAN_PLUS) return 4;
    return 6;
}

int64_t dom_plan_budget(Plan plan) {
    if (plan == PLAN_BASIC) return 6000;
    if (plan == PLAN_PLUS) return 12000;
    return 18000;
}

int64_t dom_plan_fee(Plan plan) {
    if (plan == PLAN_BASIC) return 499;
    if (plan == PLAN_PLUS) return 299;
    return 0;
}

void dom_new_subscriber(Subscriber *user, const char *uid, Plan plan, int64_t zipcode) {
    memset(user, 0, sizeof(*user));
    strncpy(user->uid, uid, CODE_LEN - 1);
    user->plan = plan;
    user->zipcode = zipcode;
    user->version = 1;
    user->day = -1;
    user->window = -1;
    user->active = true;
}

void dom_new_item(MenuItem *item, const char *item_id, const char *restaurant, int64_t price, int64_t prep, int64_t slots) {
    memset(item, 0, sizeof(*item));
    strncpy(item->item_id, item_id, CODE_LEN - 1);
    strncpy(item->restaurant, restaurant, CODE_LEN - 1);
    item->price = price;
    item->prep = prep;
    item->slots = slots;
}

int dom_find_selection(const Subscriber *user, int item_index) {
    for (int index = 0; index < user->sel_count; index++) {
        if (user->item_index[index] == item_index) {
            return index;
        }
    }
    return -1;
}

void dom_put_selection(Subscriber *user, int item_index, int64_t qty) {
    int found = dom_find_selection(user, item_index);
    if (found >= 0) {
        user->quantity[found] = qty;
        return;
    }
    if (user->sel_count < MAX_SELECTIONS) {
        user->item_index[user->sel_count] = item_index;
        user->quantity[user->sel_count] = qty;
        user->sel_count++;
    }
}

void dom_remove_selection(Subscriber *user, int item_index) {
    int found = dom_find_selection(user, item_index);
    if (found < 0) {
        return;
    }
    for (int index = found; index + 1 < user->sel_count; index++) {
        user->item_index[index] = user->item_index[index + 1];
        user->quantity[index] = user->quantity[index + 1];
    }
    user->sel_count--;
}

void dom_basket(const Subscriber *user, const MenuItem *items, int item_count, int64_t *meals, int64_t *subtotal) {
    *meals = 0;
    *subtotal = 0;
    for (int index = 0; index < user->sel_count; index++) {
        int item_index = user->item_index[index];
        if (item_index < 0 || item_index >= item_count) {
            continue;
        }
        *meals += user->quantity[index];
        *subtotal += items[item_index].price * user->quantity[index];
    }
}
