#include "app.h"

bool handle_init(State *state, History *hist, char **args, int argc, char *out) {
    if (argc != 2) {
        strcpy(out, "ERR SYNTAX");
        return false;
    }
    int cash = 0;
    int stock = 0;
    if (!parse_int(args[0], &cash) || !parse_int(args[1], &stock)) {
        strcpy(out, "ERR SYNTAX");
        return false;
    }
    if (cash < 0 || cash > 1000000000 || stock < 0 || stock > 1000000) {
        strcpy(out, "ERR ARG");
        return false;
    }
    init_state(state, cash, stock);
    hist->count = 0;
    snprintf(out, OUT_CAP, "OK INIT %d %d", cash, stock);
    return true;
}

void cmd_dish(State *state, char **args, int argc, char *out) {
    if (argc != 4) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    char name[MAX_NAME + 1];
    int price = 0;
    int units = 0;
    int prep = 0;
    if (!parse_name(args[0], name)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (!parse_int(args[1], &price) || !parse_int(args[2], &units) || !parse_int(args[3], &prep)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (price < 1 || price > 100000 || units < 1 || units > 100 || prep < 1 || prep > 600) {
        strcpy(out, "ERR ARG");
        return;
    }
    Dish *dish = find_dish(state, name);
    if (dish == NULL) {
        if (state->dish_count >= MAX_DISHES) {
            strcpy(out, "ERR LIMIT");
            return;
        }
        dish = &state->dishes[state->dish_count];
        state->dish_count += 1;
        memset(dish, 0, sizeof(Dish));
        strcpy(dish->name, name);
        dish->price = price;
        dish->units = units;
        dish->prep_ms = prep;
    } else {
        dish->price = price;
        dish->units = units;
        dish->prep_ms = prep;
    }
    snprintf(out, OUT_CAP, "OK DISH %s", name);
}

void cmd_staff(State *state, char **args, int argc, char *out) {
    if (argc != 3) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int staff_id = 0;
    int skill = 0;
    int wage = 0;
    if (!parse_int(args[0], &staff_id) || !parse_int(args[1], &skill) || !parse_int(args[2], &wage)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (staff_id < 1 || staff_id > 9999 || skill < 0 || skill > 100 || wage < 0 || wage > 100000) {
        strcpy(out, "ERR ARG");
        return;
    }
    Staff *member = find_staff(state, staff_id);
    if (member == NULL) {
        if (state->staff_count >= MAX_STAFF) {
            strcpy(out, "ERR LIMIT");
            return;
        }
        member = &state->staff[state->staff_count];
        state->staff_count += 1;
        member->id = staff_id;
        member->skill = skill;
        member->wage = wage;
    } else {
        member->skill = skill;
        member->wage = wage;
    }
    snprintf(out, OUT_CAP, "OK STAFF %d", staff_id);
}

void cmd_buy(State *state, char **args, int argc, char *out) {
    if (argc != 1) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int qty = 0;
    if (!parse_int(args[0], &qty)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (qty < 1 || qty > 1000) {
        strcpy(out, "ERR ARG");
        return;
    }
    int total = qty * UNIT_COST;
    if (state->cash < total) {
        strcpy(out, "ERR CASH");
        return;
    }
    state->cash -= total;
    state->stock += qty;
    snprintf(out, OUT_CAP, "OK BUY %d %d", qty, state->stock);
}

void cmd_serve(State *state, char **args, int argc, char *out) {
    if (argc != 2) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    char name[MAX_NAME + 1];
    int plates = 0;
    if (!parse_name(args[0], name) || !parse_int(args[1], &plates)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (plates < 1 || plates > 50) {
        strcpy(out, "ERR ARG");
        return;
    }
    Dish *dish = find_dish(state, name);
    if (dish == NULL) {
        strcpy(out, "ERR NO_DISH");
        return;
    }
    int need = dish->units * plates;
    if (need > state->stock) {
        strcpy(out, "ERR STOCK");
        return;
    }
    if (dish->prep_ms * plates > total_capacity(state)) {
        strcpy(out, "ERR CAPACITY");
        return;
    }
    int revenue = dish->price * plates;
    int cost = need * UNIT_COST;
    state->stock -= need;
    state->cash += revenue;
    state->revenue += revenue;
    state->plates += plates;
    state->cost += cost;
    dish->plates += plates;
    dish->revenue += revenue;
    dish->cost += cost;
    snprintf(out, OUT_CAP, "OK SERVE %s %d %d", name, plates, revenue);
}

void cmd_drop(State *state, char **args, int argc, char *out) {
    if (argc != 1) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    char name[MAX_NAME + 1];
    if (!parse_name(args[0], name)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int index = -1;
    int i;
    for (i = 0; i < state->dish_count; i += 1) {
        if (strcmp(state->dishes[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        strcpy(out, "ERR NO_DISH");
        return;
    }
    for (i = index + 1; i < state->dish_count; i += 1) {
        state->dishes[i - 1] = state->dishes[i];
    }
    state->dish_count -= 1;
    snprintf(out, OUT_CAP, "OK DROP %s", name);
}

void cmd_step(State *state, char *out) {
    int wages = total_wages(state);
    if (wages > state->cash) {
        strcpy(out, "ERR CASH");
        return;
    }
    state->cash -= wages;
    state->stock -= state->stock / 10;
    state->tick += 1;
    snprintf(out, OUT_CAP, "OK STEP %d %d", state->tick, state->stock);
}
