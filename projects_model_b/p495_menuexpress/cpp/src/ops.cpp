#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> fail(const string &code) {
    return vector<string>{"ERR " + code};
}
}  // namespace

OperationEngine::OperationEngine(Repository &repository, Journal &journal)
    : repository_(repository), journal_(journal) {}

vector<string> OperationEngine::register_command(
    const map<string, string> &pairs) {
    string code;
    if (check_schema(pairs, {"r", "name", "fee", "min", "eta"}, {}, code)
        != Status::Ok) {
        return fail(code);
    }
    StrResult rid = decode_id(pairs.at("r"));
    StrResult name = decode_name(pairs.at("name"));
    IntResult fee = decode_int(pairs.at("fee"), 0, 100000);
    IntResult minimum = decode_int(pairs.at("min"), 0, 100000);
    IntResult eta = decode_int(pairs.at("eta"), 1, 240);
    if (rid.status != Status::Ok || name.status != Status::Ok
        || fee.status != Status::Ok || minimum.status != Status::Ok
        || eta.status != Status::Ok) {
        return fail("ARG");
    }
    if (repository_.has_restaurant(rid.value)) {
        return fail("CONFLICT");
    }
    journal_.record_register(rid.value);
    repository_.add_restaurant(make_restaurant(rid.value, name.value,
        fee.value, minimum.value, eta.value));
    return {"OK REGISTER r=" + rid.value + " fee_cents=" + to_string(fee.value)
        + " min_cents=" + to_string(minimum.value)
        + " eta_min=" + to_string(eta.value)};
}

vector<string> OperationEngine::add_dish_command(
    const map<string, string> &pairs) {
    string code;
    if (check_schema(pairs, {"r", "d", "name", "price", "prep"}, {}, code)
        != Status::Ok) {
        return fail(code);
    }
    StrResult rid = decode_id(pairs.at("r"));
    StrResult did = decode_id(pairs.at("d"));
    StrResult name = decode_name(pairs.at("name"));
    IntResult price = decode_int(pairs.at("price"), 1, 100000);
    IntResult prep = decode_int(pairs.at("prep"), 0, 120);
    if (rid.status != Status::Ok || did.status != Status::Ok
        || name.status != Status::Ok || price.status != Status::Ok
        || prep.status != Status::Ok) {
        return fail("ARG");
    }
    if (!repository_.has_restaurant(rid.value)) {
        return fail("NOT_FOUND");
    }
    if (repository_.has_dish(did.value)) {
        return fail("CONFLICT");
    }
    journal_.record_dish(did.value);
    repository_.add_dish(make_dish(did.value, rid.value, name.value,
        price.value, prep.value));
    return {"OK ADD_DISH r=" + rid.value + " d=" + did.value
        + " price_cents=" + to_string(price.value)
        + " prep_min=" + to_string(prep.value)
        + " dish_count=" + to_string(repository_.dish_count(rid.value))};
}

vector<string> OperationEngine::build_command(
    const map<string, string> &pairs) {
    string code;
    if (check_schema(pairs, {"m", "r", "dishes", "mode"}, {}, code)
        != Status::Ok) {
        return fail(code);
    }
    StrResult mid = decode_id(pairs.at("m"));
    StrResult rid = decode_id(pairs.at("r"));
    CsvResult dish_ids = decode_csv(pairs.at("dishes"), 8);
    StrResult mode = decode_enum(pairs.at("mode"), {"delivery", "pickup"});
    if (mid.status != Status::Ok || rid.status != Status::Ok
        || dish_ids.status != Status::Ok || mode.status != Status::Ok) {
        return fail("ARG");
    }
    const Restaurant *restaurant = repository_.get_restaurant(rid.value);
    if (restaurant == nullptr) {
        return fail("NOT_FOUND");
    }
    if (repository_.has_menu(mid.value)) {
        return fail("CONFLICT");
    }
    vector<Dish> dishes;
    for (const string &did : dish_ids.values) {
        const Dish *dish = repository_.get_dish(did);
        if (dish == nullptr || dish->rid != rid.value) {
            return fail("NOT_FOUND");
        }
        dishes.push_back(*dish);
    }
    Quote quote = quote_build(*restaurant, dishes, mode.value);
    if (quote.subtotal < restaurant->min_cents) {
        return fail("MIN_ORDER");
    }
    journal_.record_build(mid.value);
    repository_.add_menu(make_menu(mid.value, rid.value, dish_ids.values,
        mode.value, quote));
    return {"OK BUILD m=" + mid.value + " subtotal_cents="
        + to_string(quote.subtotal) + " fee_cents=" + to_string(quote.fee)
        + " total_cents=" + to_string(quote.total)
        + " eta_min=" + to_string(quote.eta) + " status=DRAFT"};
}

vector<string> OperationEngine::update_command(
    const map<string, string> &pairs) {
    string code;
    if (check_schema(pairs, {"m", "status"}, {"slot"}, code) != Status::Ok) {
        return fail(code);
    }
    StrResult mid = decode_id(pairs.at("m"));
    StrResult target = decode_enum(pairs.at("status"),
        {"SCHEDULED", "CONFIRMED", "CANCELLED"});
    if (mid.status != Status::Ok || target.status != Status::Ok) {
        return fail("ARG");
    }
    i64 slot = -1;
    if (target.value == "SCHEDULED") {
        if (pairs.count("slot") == 0) {
            return fail("ARG");
        }
        IntResult decoded = decode_int(pairs.at("slot"), 0, 1440);
        if (decoded.status != Status::Ok) {
            return fail("ARG");
        }
        slot = decoded.value;
    } else if (pairs.count("slot") != 0) {
        return fail("ARG");
    }
    Menu *menu = repository_.get_menu(mid.value);
    if (menu == nullptr) {
        return fail("NOT_FOUND");
    }
    if (!transition_allowed(menu->status, target.value)) {
        return fail("STATE");
    }
    journal_.record_update(*menu);
    menu->status = target.value;
    menu->slot = slot;
    return {"OK UPDATE m=" + mid.value + " status=" + target.value
        + " slot=" + to_string(slot) + " eta_min=" + to_string(menu->eta_min)
        + " total_cents=" + to_string(menu->total_cents)};
}
