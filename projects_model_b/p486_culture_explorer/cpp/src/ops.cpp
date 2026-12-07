#include "common.hpp"
using namespace std;
namespace engine {
string Ops::register_item(const vector<string>& args) {
    if (args.size() != 6 || !valid_id(args[0])) {
        return "ERR BAD_ARG";
    }
    Item item;
    if (!parse_entity(args, item)) {
        return "ERR BAD_ARG";
    }
    if (registry.get(item.id) != nullptr) {
        return "ERR DUP";
    }
    journal.record(registry);
    registry.add(item);
    return "OK REGISTER " + item.id;
}

string Ops::update(const vector<string>& args) {
    if (args.size() != 3 || !valid_id(args[0])) {
        return "ERR BAD_ARG";
    }
    Item* item = registry.get(args[0]);
    if (item == nullptr) {
        return "ERR NOT_FOUND";
    }
    i64 score = 0;
    i64 year = 0;
    if (!parse_bound(args[1], 0, 100, score) ||
        !parse_bound(args[2], 1000, 2100, year)) {
        return "ERR BAD_ARG";
    }
    journal.record(registry);
    item->score = score;
    item->year = year;
    return "OK UPDATE " + item->id;
}

string Ops::remove_item(const vector<string>& args) {
    if (args.size() != 1 || !valid_id(args[0])) {
        return "ERR BAD_ARG";
    }
    if (registry.get(args[0]) == nullptr) {
        return "ERR NOT_FOUND";
    }
    journal.record(registry);
    registry.remove(args[0]);
    return "OK REMOVE " + args[0];
}

string Ops::rollback(const vector<string>& args) {
    i64 count = 0;
    if (args.size() != 1 || !parse_bound(args[0], 1, 1000, count)) {
        return "ERR BAD_ARG";
    }
    if (!journal.undo(registry, count)) {
        return "ERR EMPTY";
    }
    return "OK ROLLBACK " + to_string(count);
}
}
