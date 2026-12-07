#include "common.hpp"
namespace engine {
using namespace std;
static string argument(const Args &args, const string &key) {
    auto found = args.find(key);
    return found == args.end() ? "" : found->second;
}
vector<string> OperationEngine::register_dish(const Args &args) {
    reject_unknown(args, {"id", "rest", "price", "prep", "tags"});
    string did = argument(args, "id");
    string rest = argument(args, "rest");
    i64 price = parse_int_arg(args, "price", 0, 1000000, true);
    i64 prep = parse_int_arg(args, "prep", 0, 240, true);
    vector<string> tags = parse_csv(args, "tags");
    Dish dish = make_dish(did, rest, price, prep, tags);
    if (registry_.dishes.count(dish.did) != 0) throw EngineError("DUP_ID");
    journal_.record("REGISTER", registry_.snapshot());
    registry_.add_dish(dish);
    return {string("OK REGISTER id=") + dish.did};
}
vector<string> OperationEngine::order(const Args &args) {
    reject_unknown(args, {"id", "dish", "qty", "mode", "slot", "note"});
    Dish dish = registry_.get_dish(argument(args, "dish"));
    string oid = argument(args, "id");
    i64 qty = parse_int_arg(args, "qty", 1, 9, false, 1);
    string mode = parse_choice(args, "mode", {"delivery", "pickup"}, string("delivery"));
    i64 slot = parse_int_arg(args, "slot", 0, 1440, true);
    string note = args.count("note") != 0 ? args.at("note") : "-";
    Order order = make_order(oid, dish, qty, mode, slot, note);
    if (registry_.orders.count(order.oid) != 0) throw EngineError("DUP_ID");
    journal_.record("ORDER", registry_.snapshot());
    registry_.add_order(order);
    return {string("OK ORDER id=") + order.oid + " total=" + to_string(total_of(order, dish))};
}
vector<string> OperationEngine::modify(const Args &args) {
    reject_unknown(args, {"id", "qty", "mode", "slot", "note"});
    if (args.count("qty") == 0 && args.count("mode") == 0 && args.count("slot") == 0 && args.count("note") == 0) {
        throw EngineError("NO_CHANGE");
    }
    Order order = registry_.get_order(argument(args, "id"));
    Dish dish = registry_.get_dish(order.did);
    i64 qty = parse_int_arg(args, "qty", 1, 9, false, order.qty);
    string mode = parse_choice(args, "mode", {"delivery", "pickup"}, order.mode);
    i64 slot = parse_int_arg(args, "slot", 0, 1440, false, order.slot);
    string note = args.count("note") != 0 ? args.at("note") : order.note;
    Order updated = modify_order(order, dish, qty, mode, slot, note);
    journal_.record("MODIFY", registry_.snapshot());
    registry_.put_order(updated);
    return {string("OK MODIFY id=") + updated.oid + " total=" + to_string(total_of(updated, dish))};
}
vector<string> OperationEngine::cancel(const Args &args) {
    reject_unknown(args, {"id"});
    Order order = registry_.get_order(argument(args, "id"));
    if (order.status != Status::Active) throw EngineError("NOT_ACTIVE");
    journal_.record("CANCEL", registry_.snapshot());
    order.status = Status::Cancelled;
    registry_.put_order(order);
    return {string("OK CANCEL id=") + order.oid};
}
vector<string> OperationEngine::rollback(const Args &args) {
    reject_unknown(args, {"steps"});
    i64 steps = parse_int_arg(args, "steps", 1, 9, true);
    auto result = journal_.rollback(steps);
    registry_.restore(result.second);
    return {string("OK ROLLBACK steps=") + to_string(steps) + " state=RESTORED"};
}
}
