#include "common.h"

void ops_register(Registry *registry, const char *uid, Plan plan, int64_t zipcode, CommandResult *result) {
    met_init_result(result);
    Subscriber user;
    dom_new_subscriber(&user, uid, plan, zipcode);
    StatusCode status = reg_add_user(registry, &user);
    if (status != ST_OK) {
        met_error_result(result, status);
        return;
    }
    Subscriber *stored = reg_get_user(registry, uid);
    char line[LINE_LEN];
    met_render_register(line, stored);
    met_add_line(result, line);
}

void ops_catalog(Registry *registry, const char *item_id, const char *restaurant, int64_t price, int64_t prep, int64_t slots, CommandResult *result) {
    met_init_result(result);
    MenuItem item;
    dom_new_item(&item, item_id, restaurant, price, prep, slots);
    StatusCode status = reg_add_item(registry, &item);
    if (status != ST_OK) {
        met_error_result(result, status);
        return;
    }
    char line[LINE_LEN];
    met_render_item(line, &item);
    met_add_line(result, line);
}

void ops_select(Registry *registry, JournalLog *journal, const char *uid, const char *item_id, int64_t qty, CommandResult *result) {
    met_init_result(result);
    Subscriber *user = reg_get_user(registry, uid);
    int item_index = reg_find_item(registry, item_id);
    if (user == NULL || item_index < 0) {
        met_error_result(result, ST_NOT_FOUND);
        return;
    }
    Subscriber proposed = *user;
    dom_put_selection(&proposed, item_index, qty);
    int64_t meals = 0;
    int64_t subtotal = 0;
    reg_basket(registry, &proposed, &meals, &subtotal);
    if (meals > dom_plan_capacity(user->plan)) {
        met_error_result(result, ST_LIMIT);
        return;
    }
    if (subtotal > dom_plan_budget(user->plan)) {
        met_error_result(result, ST_BUDGET);
        return;
    }
    jrn_capture(journal, user);
    *user = proposed;
    user->version++;
    char line[LINE_LEN];
    met_render_basket(line, "SELECT", user, item_id, qty, meals, subtotal);
    met_add_line(result, line);
}

void ops_cancel(Registry *registry, JournalLog *journal, const char *uid, const char *item_id, CommandResult *result) {
    met_init_result(result);
    Subscriber *user = reg_get_user(registry, uid);
    int item_index = reg_find_item(registry, item_id);
    if (user == NULL || item_index < 0) {
        met_error_result(result, ST_NOT_FOUND);
        return;
    }
    if (dom_find_selection(user, item_index) < 0) {
        met_error_result(result, ST_EMPTY);
        return;
    }
    Subscriber proposed = *user;
    dom_remove_selection(&proposed, item_index);
    int64_t meals = 0;
    int64_t subtotal = 0;
    reg_basket(registry, &proposed, &meals, &subtotal);
    jrn_capture(journal, user);
    *user = proposed;
    user->version++;
    char line[LINE_LEN];
    met_render_basket(line, "CANCEL", user, item_id, 0, meals, subtotal);
    met_add_line(result, line);
}

void ops_schedule(Registry *registry, JournalLog *journal, const char *uid, int64_t day, int64_t window, CommandResult *result) {
    met_init_result(result);
    Subscriber *user = reg_get_user(registry, uid);
    if (user == NULL) {
        met_error_result(result, ST_NOT_FOUND);
        return;
    }
    int64_t meals = 0;
    int64_t subtotal = 0;
    reg_basket(registry, user, &meals, &subtotal);
    int64_t fee = dom_plan_fee(user->plan);
    jrn_capture(journal, user);
    user->day = day;
    user->window = window;
    user->version++;
    char line[LINE_LEN];
    met_render_schedule(line, user, fee, subtotal);
    met_add_line(result, line);
}

void ops_rollback(Registry *registry, JournalLog *journal, const char *uid, CommandResult *result) {
    met_init_result(result);
    Subscriber *user = reg_get_user(registry, uid);
    if (user == NULL) {
        met_error_result(result, ST_NOT_FOUND);
        return;
    }
    StatusCode status = jrn_restore(journal, user);
    if (status != ST_OK) {
        met_error_result(result, status);
        return;
    }
    int64_t meals = 0;
    int64_t subtotal = 0;
    reg_basket(registry, user, &meals, &subtotal);
    char line[LINE_LEN];
    met_render_rollback(line, user, meals, subtotal);
    met_add_line(result, line);
}
