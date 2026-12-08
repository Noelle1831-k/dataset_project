#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Result OperationEngine::register_entity(const FieldSet &fields) {
    for (const char *required : {"id", "name", "kind", "risk"}) {
        if (!fields.has(required)) {
            return {false, "ERR MISSING_FIELD"};
        }
    }
    IntResult risk = lex_parse_integer(fields.get("risk"), 0, 100);
    if (!risk.ok()) {
        return {false, "ERR " + risk.code};
    }
    EntityResult built = dom_make_entity(fields.get("id"), fields.get("name"),
                                         fields.get("kind"),
                                         static_cast<int>(risk.value),
                                         registry_.take_seq());
    if (!built.ok()) {
        return {false, "ERR " + built.code};
    }
    if (!registry_.add(built.entity)) {
        return {false, "ERR DUPLICATE_ID"};
    }
    journal_.record_register(built.entity.ident);
    ostringstream line;
    line << "OK REGISTER id=" << built.entity.ident
         << " risk=" << built.entity.risk << " status=active";
    return {true, line.str()};
}

Result OperationEngine::update(const FieldSet &fields) {
    if (!fields.has("id")) {
        return {false, "ERR MISSING_FIELD"};
    }
    const Entity *current = registry_.get(fields.get("id"));
    if (current == nullptr) {
        return {false, "ERR NOT_FOUND"};
    }
    if (fields.size() == 1) {
        return {false, "ERR NO_CHANGES"};
    }
    Entity candidate = dom_clone(*current);
    if (fields.has("risk")) {
        IntResult value = lex_parse_integer(fields.get("risk"), 0, 100);
        if (!value.ok()) {
            return {false, "ERR " + value.code};
        }
        candidate.risk = static_cast<int>(value.value);
    }
    if (fields.has("status")) {
        TextResult value = lex_parse_choice(
            fields.get("status"), {"active", "quarantined", "removed"});
        if (!value.ok()) {
            return {false, "ERR BAD_STATUS"};
        }
        candidate.status = value.value;
    }
    if (fields.has("name")) {
        if (!dom_valid_token(fields.get("name"), kMaxName)) {
            return {false, "ERR BAD_NAME"};
        }
        candidate.name = fields.get("name");
    }
    journal_.record_mutation(*current);
    registry_.put(candidate);
    ostringstream line;
    line << "OK UPDATE id=" << candidate.ident << " risk=" << candidate.risk
         << " status=" << candidate.status;
    return {true, line.str()};
}

Result OperationEngine::quarantine(const FieldSet &fields) {
    if (!fields.has("id")) {
        return {false, "ERR MISSING_FIELD"};
    }
    const Entity *current = registry_.get(fields.get("id"));
    if (current == nullptr) {
        return {false, "ERR NOT_FOUND"};
    }
    if (current->status == "removed") {
        return {false, "ERR INVALID_STATE"};
    }
    if (current->status == "quarantined") {
        return {false, "ERR ALREADY_QUARANTINED"};
    }
    journal_.record_mutation(*current);
    Entity candidate = dom_clone(*current);
    candidate.status = "quarantined";
    registry_.put(candidate);
    ostringstream line;
    line << "OK QUARANTINE id=" << candidate.ident << " status=quarantined";
    return {true, line.str()};
}

Result OperationEngine::rollback(const FieldSet &fields) {
    if (!fields.has("count")) {
        return {false, "ERR MISSING_FIELD"};
    }
    IntResult count = lex_parse_integer(fields.get("count"), 1, 1000);
    if (!count.ok()) {
        return {false, "ERR " + count.code};
    }
    pair<int, string> replay =
        journal_.replay(registry_, static_cast<int>(count.value));
    if (!replay.second.empty()) {
        return {false, "ERR " + replay.second};
    }
    ostringstream line;
    line << "OK ROLLBACK restored=" << replay.first
         << " remaining=" << journal_.size();
    return {true, line.str()};
}
