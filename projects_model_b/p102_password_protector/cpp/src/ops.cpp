#include "../src/common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::handle_register(const Tokens& tokens) {
    require_keys(tokens, {"id", "service", "upper", "lower", "digits",
                          "symbols", "age"});
    const string& ident = tokens.values.at("id");
    const string& service = tokens.values.at("service");
    if (!valid_label(ident, 32) || !valid_label(service, 24)) {
        fail("ARG");
    }
    if (registry_.has_active(ident)) {
        fail("EXISTS");
    }
    i64 upper = int_field(tokens, "upper", 0, MAX_LENGTH);
    i64 lower = int_field(tokens, "lower", 0, MAX_LENGTH);
    i64 digits = int_field(tokens, "digits", 0, MAX_LENGTH);
    i64 symbols = int_field(tokens, "symbols", 0, MAX_LENGTH);
    i64 age = int_field(tokens, "age", 0, MAX_AGE);
    Record record = build_record(ident, service, upper, lower, digits, symbols,
                                 age);
    Record* previous = registry_.get_any(ident);
    journal_.capture("REGISTER", ident, previous);
    registry_.put(record);
    string verdict = policy_ok(record) ? "OK" : "FAIL";
    ostringstream out;
    out << "OK REGISTER id=" << ident << " score=" << record.score
        << " status=" << record.status << " version=1 policy=" << verdict;
    return {out.str()};
}

vector<string> OperationEngine::handle_update(const Tokens& tokens) {
    const vector<string> optional{"service", "upper", "lower", "digits",
                                  "symbols", "age"};
    require_keys(tokens, {"id"}, optional);
    const string& ident = tokens.values.at("id");
    if (!valid_label(ident, 32)) {
        fail("ARG");
    }
    bool changes = false;
    for (const string& key : optional) {
        if (tokens.has(key)) {
            changes = true;
        }
    }
    if (!changes) {
        fail("ARG");
    }
    Record& old = registry_.get_active(ident);
    string service = tokens.has("service") ? tokens.values.at("service")
                                           : old.service;
    if (!valid_label(service, 24)) {
        fail("ARG");
    }
    i64 upper = tokens.has("upper") ? int_field(tokens, "upper", 0, MAX_LENGTH)
                                    : old.upper;
    i64 lower = tokens.has("lower") ? int_field(tokens, "lower", 0, MAX_LENGTH)
                                    : old.lower;
    i64 digits = tokens.has("digits") ? int_field(tokens, "digits", 0, MAX_LENGTH)
                                      : old.digits;
    i64 symbols = tokens.has("symbols")
                      ? int_field(tokens, "symbols", 0, MAX_LENGTH)
                      : old.symbols;
    i64 age = tokens.has("age") ? int_field(tokens, "age", 0, MAX_AGE) : old.age;
    Record record = build_record(ident, service, upper, lower, digits, symbols,
                                 age, old.version + 1);
    journal_.capture("UPDATE", ident, &old);
    registry_.put(record);
    string verdict = policy_ok(record) ? "OK" : "FAIL";
    ostringstream out;
    out << "OK UPDATE id=" << ident << " score=" << record.score
        << " status=" << record.status << " version=" << record.version
        << " policy=" << verdict;
    return {out.str()};
}

vector<string> OperationEngine::handle_remove(const Tokens& tokens) {
    require_keys(tokens, {"id"});
    const string& ident = tokens.values.at("id");
    if (!valid_label(ident, 32)) {
        fail("ARG");
    }
    Record old = registry_.get_active(ident);
    journal_.capture("REMOVE", ident, &old);
    Record archived = old;
    archived.active = false;
    registry_.put(archived);
    return {"OK REMOVE id=" + ident};
}

vector<string> OperationEngine::handle_rollback(const Tokens& tokens) {
    require_keys(tokens, {"n"});
    i64 steps = int_field(tokens, "n", 1, 10000);
    if (static_cast<size_t>(steps) > journal_.size()) {
        fail("EMPTY");
    }
    i64 done = journal_.rollback(registry_, steps);
    ostringstream out;
    out << "OK ROLLBACK steps=" << done;
    return {out.str()};
}
