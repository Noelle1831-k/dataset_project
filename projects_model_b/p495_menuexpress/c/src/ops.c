#include "common.h"

static void ops_fail(Output *output, const char *code) {
    out_error(output, code);
}

void ops_register(Repository *repository, Journal *journal, const Line *line,
                  Output *output) {
    const char *required[] = {"r", "name", "fee", "min", "eta"};
    char rid[ME_ID_MAX];
    char name[ME_NAME_MAX];
    int64_t fee;
    int64_t minimum;
    int64_t eta;
    if (lex_schema(line, required, 5, NULL, 0) != ST_OK
        || lex_id(lex_value(line, "r"), rid) != ST_OK
        || lex_name(lex_value(line, "name"), name) != ST_OK
        || lex_int(lex_value(line, "fee"), 0, 100000, &fee) != ST_OK
        || lex_int(lex_value(line, "min"), 0, 100000, &minimum) != ST_OK
        || lex_int(lex_value(line, "eta"), 1, 240, &eta) != ST_OK) {
        ops_fail(output, "ARG");
        return;
    }
    if (reg_find_restaurant(repository, rid) != NULL) {
        ops_fail(output, "CONFLICT");
        return;
    }
    jrn_record_register(journal, rid);
    {
        Restaurant restaurant;
        dom_make_restaurant(&restaurant, rid, name, fee, minimum, eta);
        reg_add_restaurant(repository, &restaurant);
    }
    out_add(output, "OK REGISTER r=%s fee_cents=%" PRId64
            " min_cents=%" PRId64 " eta_min=%" PRId64,
            rid, fee, minimum, eta);
}

void ops_add_dish(Repository *repository, Journal *journal, const Line *line,
                  Output *output) {
    const char *required[] = {"r", "d", "name", "price", "prep"};
    char rid[ME_ID_MAX];
    char did[ME_ID_MAX];
    char name[ME_NAME_MAX];
    int64_t price;
    int64_t prep;
    if (lex_schema(line, required, 5, NULL, 0) != ST_OK
        || lex_id(lex_value(line, "r"), rid) != ST_OK
        || lex_id(lex_value(line, "d"), did) != ST_OK
        || lex_name(lex_value(line, "name"), name) != ST_OK
        || lex_int(lex_value(line, "price"), 1, 100000, &price) != ST_OK
        || lex_int(lex_value(line, "prep"), 0, 120, &prep) != ST_OK) {
        ops_fail(output, "ARG");
        return;
    }
    if (reg_find_restaurant(repository, rid) == NULL) {
        ops_fail(output, "NOT_FOUND");
        return;
    }
    if (reg_find_dish(repository, did) != NULL) {
        ops_fail(output, "CONFLICT");
        return;
    }
    jrn_record_dish(journal, did);
    {
        Dish dish;
        dom_make_dish(&dish, did, rid, name, price, prep);
        reg_add_dish(repository, &dish);
    }
    out_add(output, "OK ADD_DISH r=%s d=%s price_cents=%" PRId64
            " prep_min=%" PRId64 " dish_count=%d",
            rid, did, price, prep, reg_dish_count_for(repository, rid));
}

void ops_build(Repository *repository, Journal *journal, const Line *line,
               Output *output) {
    const char *required[] = {"m", "r", "dishes", "mode"};
    const char *modes[] = {"delivery", "pickup"};
    char mid[ME_ID_MAX];
    char rid[ME_ID_MAX];
    char ids[ME_MAX_MENU_DISHES][ME_ID_MAX];
    char mode[ME_MODE_MAX];
    int id_count = 0;
    Restaurant *restaurant;
    Quote quote;
    Menu *conflict;
    Dish chosen[ME_MAX_MENU_DISHES];
    int index;
    if (lex_schema(line, required, 4, NULL, 0) != ST_OK
        || lex_id(lex_value(line, "m"), mid) != ST_OK
        || lex_id(lex_value(line, "r"), rid) != ST_OK
        || lex_csv(lex_value(line, "dishes"), ids, ME_MAX_MENU_DISHES, &id_count) != ST_OK
        || lex_enum(lex_value(line, "mode"), modes, 2, mode, sizeof(mode)) != ST_OK) {
        ops_fail(output, "ARG");
        return;
    }
    restaurant = reg_find_restaurant(repository, rid);
    if (restaurant == NULL) {
        ops_fail(output, "NOT_FOUND");
        return;
    }
    conflict = reg_find_menu(repository, mid);
    if (conflict != NULL) {
        ops_fail(output, "CONFLICT");
        return;
    }
    for (index = 0; index < id_count; ++index) {
        Dish *dish = reg_find_dish(repository, ids[index]);
        if (dish == NULL || strcmp(dish->rid, rid) != 0) {
            ops_fail(output, "NOT_FOUND");
            return;
        }
        chosen[index] = *dish;
    }
    dom_quote(restaurant, chosen, id_count, mode, &quote);
    if (quote.subtotal < restaurant->min_cents) {
        ops_fail(output, "MIN_ORDER");
        return;
    }
    jrn_record_build(journal, mid);
    {
        Menu menu;
        const char *id_refs[ME_MAX_MENU_DISHES];
        for (index = 0; index < id_count; ++index) {
            id_refs[index] = ids[index];
        }
        dom_make_menu(&menu, mid, rid, id_refs, id_count, mode, &quote);
        reg_add_menu(repository, &menu);
    }
    out_add(output, "OK BUILD m=%s subtotal_cents=%" PRId64
            " fee_cents=%" PRId64 " total_cents=%" PRId64
            " eta_min=%" PRId64 " status=DRAFT",
            mid, quote.subtotal, quote.fee, quote.total, quote.eta);
}

void ops_update(Repository *repository, Journal *journal, const Line *line,
                Output *output) {
    const char *required[] = {"m", "status"};
    const char *optional[] = {"slot"};
    const char *targets[] = {"SCHEDULED", "CONFIRMED", "CANCELLED"};
    char mid[ME_ID_MAX];
    char target[ME_STATUS_MAX];
    int64_t slot = -1;
    Menu *menu;
    if (lex_schema(line, required, 2, optional, 1) != ST_OK
        || lex_id(lex_value(line, "m"), mid) != ST_OK
        || lex_enum(lex_value(line, "status"), targets, 3,
                    target, sizeof(target)) != ST_OK) {
        ops_fail(output, "ARG");
        return;
    }
    if (strcmp(target, "SCHEDULED") == 0) {
        if (lex_value(line, "slot") == NULL
            || lex_int(lex_value(line, "slot"), 0, 1440, &slot) != ST_OK) {
            ops_fail(output, "ARG");
            return;
        }
    } else if (lex_value(line, "slot") != NULL) {
        ops_fail(output, "ARG");
        return;
    }
    menu = reg_find_menu(repository, mid);
    if (menu == NULL) {
        ops_fail(output, "NOT_FOUND");
        return;
    }
    if (!dom_transition_allowed(menu->status, target)) {
        ops_fail(output, "STATE");
        return;
    }
    jrn_record_update(journal, menu);
    strcpy(menu->status, target);
    menu->slot = slot;
    out_add(output, "OK UPDATE m=%s status=%s slot=%" PRId64
            " eta_min=%" PRId64 " total_cents=%" PRId64,
            mid, target, slot, menu->eta_min, menu->total_cents);
}
