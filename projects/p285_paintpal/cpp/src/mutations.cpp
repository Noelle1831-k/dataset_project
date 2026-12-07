#include "app.hpp"

namespace paintpal {
namespace mutations {

static bool same_value(const Item &item, const std::string &field,
                       const std::string &value, int number) {
    if (field == "layer") {
        return item.layer == number;
    }
    if (field == "x") {
        return item.x == number;
    }
    if (field == "y") {
        return item.y == number;
    }
    if (field == "w") {
        return item.w == number;
    }
    if (field == "h") {
        return item.h == number;
    }
    if (field == "color") {
        return item.color == value;
    }
    if (field == "brush") {
        return item.brush == value;
    }
    if (field == "size") {
        return item.size == number;
    }
    if (field == "opacity") {
        return item.opacity == number;
    }
    return item.blend == value;
}

static void assign_value(Item &item, const std::string &field,
                         const std::string &value, int number) {
    if (field == "layer") {
        item.layer = number;
    } else if (field == "x") {
        item.x = number;
    } else if (field == "y") {
        item.y = number;
    } else if (field == "w") {
        item.w = number;
    } else if (field == "h") {
        item.h = number;
    } else if (field == "color") {
        item.color = value;
    } else if (field == "brush") {
        item.brush = value;
    } else if (field == "size") {
        item.size = number;
    } else if (field == "opacity") {
        item.opacity = number;
    } else {
        item.blend = value;
    }
}

std::vector<std::string> add_stroke(Store &state, const std::vector<std::string> &args) {
    Item item;
    std::string err;
    if (!parser::parse_stroke(args, item, err)) {
        return {err};
    }
    if (store::find_item(state, item.id) != nullptr) {
        return {"ERR DUPLICATE"};
    }
    store::insert_item(state, item);
    history::record(state, "ADD", item.id, &item);
    return {"OK STROKE " + item.id};
}

std::vector<std::string> modify_stroke(Store &state, const std::vector<std::string> &args) {
    std::string ident;
    std::string field;
    std::string value;
    std::string err;
    if (!parser::parse_modify(args, ident, field, value, err)) {
        return {err};
    }
    Item *item = store::find_item(state, ident);
    if (item == nullptr) {
        return {"ERR NOTFOUND"};
    }
    int number = 0;
    if (field != "color" && field != "brush" && field != "blend") {
        parser::parse_uint(value, number);
    }
    if (same_value(*item, field, value, number)) {
        return {"OK MODIFY " + ident};
    }
    Item previous = *item;
    history::record(state, "UPDATE", ident, &previous);
    assign_value(*item, field, value, number);
    return {"OK MODIFY " + ident};
}

std::vector<std::string> delete_stroke(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    const std::string &ident = args[0];
    if (!parser::valid_id(ident)) {
        return {"ERR ID"};
    }
    Item *item = store::find_item(state, ident);
    if (item == nullptr) {
        return {"ERR NOTFOUND"};
    }
    Item previous = *item;
    store::remove_item(state, ident);
    history::record(state, "DELETE", ident, &previous);
    return {"OK DELETE " + ident};
}

}
}
