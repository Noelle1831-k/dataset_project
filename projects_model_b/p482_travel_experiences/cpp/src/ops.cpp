#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const vector<string> kUpdateKeys = {"id", "cost", "slots", "status", "duration"};
const vector<string> kRollbackKeys = {"n"};

void require_exact_keys(const FieldMap &values, const vector<string> &keys) {
    for (const auto &entry : values.entries) {
        if (find(keys.begin(), keys.end(), entry.first) == keys.end()) {
            throw Fault("EXTRA_ARG");
        }
    }
    for (const auto &key : keys) {
        if (!values.has(key)) {
            throw Fault("BAD_FIELD");
        }
    }
}

void require_known_keys(const FieldMap &values, const vector<string> &keys) {
    for (const auto &entry : values.entries) {
        if (find(keys.begin(), keys.end(), entry.first) == keys.end()) {
            throw Fault("EXTRA_ARG");
        }
    }
}

string read_ident(const FieldMap &values) {
    return parse_word(values.get("id"), 1, 32, ID_ALPHABET, "BAD_ID");
}

}  // namespace

bool OperationEngine::handles(const string &command) const {
    return command == "REGISTER" || command == "UPDATE" || command == "REMOVE" ||
           command == "BOOK" || command == "REVIEW" || command == "ROLLBACK";
}

vector<string> OperationEngine::execute(const string &command, const FieldMap &fields) {
    if (command == "REGISTER") {
        return do_register(fields);
    }
    if (command == "UPDATE") {
        return do_update(fields);
    }
    if (command == "REMOVE") {
        return do_remove(fields);
    }
    if (command == "BOOK") {
        return do_book(fields);
    }
    if (command == "REVIEW") {
        return do_review(fields);
    }
    if (command == "ROLLBACK") {
        return do_rollback(fields);
    }
    throw Fault("UNKNOWN_CMD");
}

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}

Experience &OperationEngine::require_entity(const string &ident) {
    Experience *exp = registry_.get(ident);
    if (exp == nullptr) {
        throw Fault("NOT_FOUND");
    }
    return *exp;
}

vector<string> OperationEngine::do_register(const FieldMap &values) {
    Experience exp = build_experience(values);
    if (registry_.has(exp.ident)) {
        throw Fault("DUP_ID");
    }
    registry_.add(exp);
    journal_.record_register(exp.ident);
    return {"OK REGISTER id=" + exp.ident};
}

vector<string> OperationEngine::do_update(const FieldMap &values) {
    require_known_keys(values, kUpdateKeys);
    if (!values.has("id")) {
        throw Fault("BAD_FIELD");
    }
    string ident = read_ident(values);
    Experience &exp = require_entity(ident);
    if (values.size() == 1) {
        throw Fault("NO_FIELDS");
    }
    vector<pair<string, UpdateValue>> parsed;
    for (const auto &entry : values.entries) {
        if (entry.first != "id") {
            parsed.emplace_back(entry.first, validate_update(entry.first, entry.second));
        }
    }
    Experience before = exp;
    for (const auto &item : parsed) {
        if (item.second.textual) {
            exp.status = item.second.text;
        } else if (item.first == "cost") {
            exp.cost = item.second.number;
        } else if (item.first == "slots") {
            exp.slots = item.second.number;
        } else if (item.first == "duration") {
            exp.duration = item.second.number;
        }
    }
    journal_.record_update(before);
    return {"OK UPDATE id=" + ident};
}

vector<string> OperationEngine::do_remove(const FieldMap &values) {
    require_exact_keys(values, {"id"});
    string ident = read_ident(values);
    Experience &exp = require_entity(ident);
    Experience before = exp;
    registry_.remove(ident);
    journal_.record_remove(before);
    return {"OK REMOVE id=" + ident};
}

vector<string> OperationEngine::do_book(const FieldMap &values) {
    require_exact_keys(values, {"id", "guests"});
    string ident = read_ident(values);
    i64 guests = parse_range(values.get("guests"), 1, 20);
    Experience &exp = require_entity(ident);
    if (!exp.active()) {
        throw Fault("PAUSED");
    }
    if (exp.slots < guests) {
        throw Fault("NO_SLOTS");
    }
    i64 total = exp.apply_booking(guests);
    journal_.record_book(ident, guests, total);
    return {"OK BOOK id=" + ident + " guests=" + to_string(guests) +
            " total=" + to_string(total) + " left=" + to_string(exp.slots)};
}

vector<string> OperationEngine::do_review(const FieldMap &values) {
    require_exact_keys(values, {"id", "rating"});
    string ident = read_ident(values);
    i64 rating = parse_range(values.get("rating"), 1, 5);
    Experience &exp = require_entity(ident);
    i64 average = exp.add_review(rating);
    journal_.record_review(ident, rating);
    return {"OK REVIEW id=" + ident + " rating_bp=" + to_string(average) +
            " reviews=" + to_string(exp.rating_count)};
}

vector<string> OperationEngine::do_rollback(const FieldMap &values) {
    require_known_keys(values, kRollbackKeys);
    i64 count = 1;
    if (values.has("n")) {
        count = parse_range(values.get("n"), 1, 100);
    }
    int undone = journal_.undo(registry_, static_cast<int>(count));
    if (undone < 0) {
        throw Fault("NO_HISTORY");
    }
    return {"OK ROLLBACK undone=" + to_string(undone) +
            " remaining=" + to_string(journal_.depth())};
}

}  // namespace engine
