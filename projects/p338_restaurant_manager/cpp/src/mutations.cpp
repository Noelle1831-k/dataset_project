#include "app.hpp"

std::string add_dish(State &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    std::string name;
    int price = 0;
    int units = 0;
    int prep = 0;
    if (!parse_name(args[0], name)) {
        return "ERR SYNTAX";
    }
    if (!parse_int(args[1], price) || !parse_int(args[2], units) || !parse_int(args[3], prep)) {
        return "ERR SYNTAX";
    }
    if (price < 1 || price > 100000 || units < 1 || units > 100 || prep < 1 || prep > 600) {
        return "ERR ARG";
    }
    Dish *dish = find_dish(state, name);
    if (dish == nullptr) {
        if (static_cast<int>(state.dishes.size()) >= MAX_DISHES) {
            return "ERR LIMIT";
        }
        Dish fresh{name, price, units, prep, 0, 0, 0};
        state.dishes.push_back(fresh);
    } else {
        dish->price = price;
        dish->units = units;
        dish->prep_ms = prep;
    }
    return "OK DISH " + name;
}

std::string add_staff(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    int staff_id = 0;
    int skill = 0;
    int wage = 0;
    if (!parse_int(args[0], staff_id) || !parse_int(args[1], skill) || !parse_int(args[2], wage)) {
        return "ERR SYNTAX";
    }
    if (staff_id < 1 || staff_id > 9999 || skill < 0 || skill > 100 || wage < 0 || wage > 100000) {
        return "ERR ARG";
    }
    Staff *member = find_staff(state, staff_id);
    if (member == nullptr) {
        if (static_cast<int>(state.staff.size()) >= MAX_STAFF) {
            return "ERR LIMIT";
        }
        Staff fresh{staff_id, skill, wage};
        state.staff.push_back(fresh);
    } else {
        member->skill = skill;
        member->wage = wage;
    }
    return "OK STAFF " + std::to_string(staff_id);
}

std::string buy(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    int qty = 0;
    if (!parse_int(args[0], qty)) {
        return "ERR SYNTAX";
    }
    if (qty < 1 || qty > 1000) {
        return "ERR ARG";
    }
    int total = qty * UNIT_COST;
    if (state.cash < total) {
        return "ERR CASH";
    }
    state.cash -= total;
    state.stock += qty;
    return "OK BUY " + std::to_string(qty) + " " + std::to_string(state.stock);
}

std::string serve(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    std::string name;
    int plates = 0;
    if (!parse_name(args[0], name) || !parse_int(args[1], plates)) {
        return "ERR SYNTAX";
    }
    if (plates < 1 || plates > 50) {
        return "ERR ARG";
    }
    Dish *dish = find_dish(state, name);
    if (dish == nullptr) {
        return "ERR NO_DISH";
    }
    int need = dish->units * plates;
    if (need > state.stock) {
        return "ERR STOCK";
    }
    if (dish->prep_ms * plates > total_capacity(state)) {
        return "ERR CAPACITY";
    }
    int revenue = dish->price * plates;
    int cost = need * UNIT_COST;
    state.stock -= need;
    state.cash += revenue;
    state.revenue += revenue;
    state.plates += plates;
    state.cost += cost;
    dish->plates += plates;
    dish->revenue += revenue;
    dish->cost += cost;
    return "OK SERVE " + name + " " + std::to_string(plates) + " " + std::to_string(revenue);
}

std::string drop_dish(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    std::string name;
    if (!parse_name(args[0], name)) {
        return "ERR SYNTAX";
    }
    int index = -1;
    for (std::size_t i = 0; i < state.dishes.size(); i += 1) {
        if (state.dishes[i].name == name) {
            index = static_cast<int>(i);
            break;
        }
    }
    if (index < 0) {
        return "ERR NO_DISH";
    }
    state.dishes.erase(state.dishes.begin() + index);
    return "OK DROP " + name;
}

std::string close_tick(State &state) {
    int wages = total_wages(state);
    if (wages > state.cash) {
        return "ERR CASH";
    }
    state.cash -= wages;
    state.stock -= state.stock / 10;
    state.tick += 1;
    return "OK STEP " + std::to_string(state.tick) + " " + std::to_string(state.stock);
}
