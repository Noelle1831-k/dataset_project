#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> kFilterFields = {"kind", "tag", "min", "max"};
}

Status engine::parse_filter(const vector<string>& tokens, Filter& filter,
                            string& error) {
    Fields fields;
    if (parse_fields(tokens, 0, kFilterFields, fields, error) != Status::Ok) {
        return Status::BadArg;
    }
    for (const Field& field : fields) {
        if (field.key == "kind") {
            if (!is_kind(field.value)) {
                error = "ERR ARG";
                return Status::BadArg;
            }
            filter.has_kind = true;
            filter.kind = field.value;
        } else if (field.key == "tag") {
            if (!valid_text(field.value)) {
                error = "ERR ARG";
                return Status::BadArg;
            }
            filter.has_tag = true;
            filter.tag = field.value;
        } else if (field.key == "min" || field.key == "max") {
            i64 value = 0;
            if (parse_integer(field.value, 0, 1000, value, error) != Status::Ok) {
                return Status::BadArg;
            }
            if (field.key == "min") {
                filter.has_min = true;
                filter.min_weight = static_cast<int>(value);
            } else {
                filter.has_max = true;
                filter.max_weight = static_cast<int>(value);
            }
        }
    }
    if (filter.has_min && filter.has_max && filter.min_weight > filter.max_weight) {
        error = "ERR RANGE";
        return Status::BadArg;
    }
    return Status::Ok;
}

vector<Element> engine::filter_items(const vector<Element>& items, const Filter& filter) {
    vector<Element> selected;
    for (const Element& item : items) {
        if (filter.has_kind && item.kind != filter.kind) continue;
        if (filter.has_tag && item.tag != filter.tag) continue;
        if (filter.has_min && item.weight < filter.min_weight) continue;
        if (filter.has_max && item.weight > filter.max_weight) continue;
        selected.push_back(item);
    }
    sort(selected.begin(), selected.end(),
         [](const Element& left, const Element& right) { return left.id < right.id; });
    return selected;
}

vector<Element> engine::ranked_items(const vector<Element>& items, int limit) {
    vector<Element> ranked = items;
    sort(ranked.begin(), ranked.end(), [](const Element& left, const Element& right) {
        if (left.weight != right.weight) return left.weight > right.weight;
        return left.id < right.id;
    });
    if (limit <= 0) return {};
    if (static_cast<size_t>(limit) < ranked.size()) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
