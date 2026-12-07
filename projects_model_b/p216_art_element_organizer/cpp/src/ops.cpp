#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> kRegisterFields = {"id", "name", "kind", "tag", "weight"};
const vector<string> kUpdateFields = {"id", "name", "kind", "tag", "weight"};
const vector<string> kRemoveFields = {"id"};
const vector<string> kRollbackFields = {"n"};
}

vector<string> OperationEngine::register_assets(const vector<string>& tokens) {
    Fields fields;
    string error;
    if (parse_fields(tokens, 0, kRegisterFields, fields, error) != Status::Ok) {
        return {error};
    }
    Element element;
    if (build_element(fields, element, error) != Status::Ok) return {error};
    if (!registry.add(element)) return {"ERR EXISTS"};
    journal.record(registry);
    return {"OK REGISTER " + element.id};
}

vector<string> OperationEngine::update_asset(const vector<string>& tokens) {
    Fields fields;
    string error;
    if (parse_fields(tokens, 0, kUpdateFields, fields, error) != Status::Ok) {
        return {error};
    }
    string ident;
    if (!field_value(fields, "id", ident) || !valid_id(ident)) return {"ERR ARG"};
    Element* target = registry.find(ident);
    if (target == nullptr) return {"ERR NOT_FOUND"};
    Fields patch;
    for (const Field& field : fields) {
        if (field.key != "id") patch.push_back(field);
    }
    if (validate_patch(patch, error) != Status::Ok) return {error};
    Element next = *target;
    for (const Field& field : patch) {
        if (field.key == "name") {
            next.name = field.value;
        } else if (field.key == "kind") {
            next.kind = field.value;
        } else if (field.key == "tag") {
            next.tag = field.value;
        } else if (field.key == "weight") {
            i64 parsed = 0;
            if (parse_integer(field.value, 0, 1000, parsed, error) != Status::Ok) {
                return {error};
            }
            next.weight = static_cast<int>(parsed);
        }
    }
    registry.replace(next);
    journal.record(registry);
    return {"OK UPDATE " + ident};
}

vector<string> OperationEngine::remove_asset(const vector<string>& tokens) {
    Fields fields;
    string error;
    if (parse_fields(tokens, 0, kRemoveFields, fields, error) != Status::Ok) {
        return {error};
    }
    string ident;
    if (!field_value(fields, "id", ident) || !valid_id(ident)) return {"ERR ARG"};
    if (!registry.erase(ident)) return {"ERR NOT_FOUND"};
    journal.record(registry);
    return {"OK REMOVE " + ident};
}

vector<string> OperationEngine::rollback(const vector<string>& tokens) {
    Fields fields;
    string error;
    if (parse_fields(tokens, 0, kRollbackFields, fields, error) != Status::Ok
        || !has_field(fields, "n")) {
        return {"ERR ARG"};
    }
    string text;
    field_value(fields, "n", text);
    i64 count = 0;
    if (parse_integer(text, 1, 1000000, count, error) != Status::Ok) return {error};
    map<string, Element> state;
    if (!journal.rollback(static_cast<int>(count), state)) return {"ERR HISTORY"};
    registry.restore(state);
    return {"OK ROLLBACK " + to_string(count)};
}
