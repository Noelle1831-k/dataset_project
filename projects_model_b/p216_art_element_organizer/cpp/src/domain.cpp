#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const char* const kKinds[] = {"image", "icon", "shape", "layer"};
const int kMaxWeight = 1000;
}

bool engine::is_kind(const string& value) {
    for (const char* kind : kKinds) {
        if (value == kind) return true;
    }
    return false;
}

Status engine::build_element(const Fields& fields, Element& element, string& error) {
    if (fields.size() != 5) {
        error = "ERR ARG";
        return Status::BadArg;
    }
    string id;
    string name;
    string kind;
    string tag;
    string weight;
    if (!field_value(fields, "id", id) || !field_value(fields, "name", name)
        || !field_value(fields, "kind", kind) || !field_value(fields, "tag", tag)
        || !field_value(fields, "weight", weight)) {
        error = "ERR ARG";
        return Status::BadArg;
    }
    if (!valid_id(id) || !valid_text(name) || !valid_text(tag) || !is_kind(kind)) {
        error = "ERR ARG";
        return Status::BadArg;
    }
    i64 parsed = 0;
    Status status = parse_integer(weight, 0, kMaxWeight, parsed, error);
    if (status != Status::Ok) return status;
    element = Element{id, name, kind, tag, static_cast<int>(parsed)};
    return Status::Ok;
}

Status engine::validate_patch(Fields& patch, string& error) {
    if (patch.empty()) {
        error = "ERR ARG";
        return Status::BadArg;
    }
    for (Field& field : patch) {
        if (field.key == "name" || field.key == "tag") {
            if (!valid_text(field.value)) {
                error = "ERR ARG";
                return Status::BadArg;
            }
        } else if (field.key == "kind") {
            if (!is_kind(field.value)) {
                error = "ERR ARG";
                return Status::BadArg;
            }
        } else if (field.key == "weight") {
            i64 parsed = 0;
            Status status = parse_integer(field.value, 0, kMaxWeight, parsed, error);
            if (status != Status::Ok) return status;
            field.value = to_string(parsed);
        }
    }
    return Status::Ok;
}
