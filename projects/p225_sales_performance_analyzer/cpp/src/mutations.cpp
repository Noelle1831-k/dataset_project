#include "app.hpp"

void apply_add(Store &store, History &history, const std::vector<std::string> &tokens,
               std::vector<std::string> &out) {
    expect_argc(tokens, 6);
    int rid = parse_id(tokens[1]);
    std::string rep = parse_name(tokens[2]);
    std::string region = parse_region(tokens[3]);
    int amount = parse_amount(tokens[4]);
    int units = parse_units(tokens[5]);
    if (has_record(store, rid)) {
        fail("DUP");
    }
    Record rec = make_record(rid, rep, region, amount, units);
    insert_record(store, rec);
    Action action = Action{"ADD", rid, amount, units, rec};
    history_record(history, action);
    out.push_back("OK ADD " + std::to_string(rid));
}

void apply_update(Store &store, History &history, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out) {
    expect_argc(tokens, 4);
    int rid = parse_id(tokens[1]);
    int amount = parse_amount(tokens[2]);
    int units = parse_units(tokens[3]);
    Record rec = require_record(store, rid);
    Action action = Action{"UPDATE", rid, rec.amount, rec.units, Record{}};
    if (amount != rec.amount || units != rec.units) {
        replace_record(store, rid, amount, units);
    }
    history_record(history, action);
    out.push_back("OK UPDATE " + std::to_string(rid));
}

void apply_delete(Store &store, History &history, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out) {
    expect_argc(tokens, 2);
    int rid = parse_id(tokens[1]);
    Record rec = require_record(store, rid);
    remove_record(store, rid, nullptr);
    Action action = Action{"DEL", rid, rec.amount, rec.units, rec};
    history_record(history, action);
    out.push_back("OK DEL " + std::to_string(rid));
}

void apply_undo(Store &store, History &history, std::vector<std::string> &out) {
    Action action;
    if (!history_pop(history, &action)) {
        fail("EMPTY");
    }
    std::string op = apply_inverse(store, action);
    if (op == "NONE") {
        fail("EMPTY");
    }
    out.push_back("OK UNDO " + op + " " + std::to_string(action.id));
}
