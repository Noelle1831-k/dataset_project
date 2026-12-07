#include "common.hpp"

namespace engine {

namespace {

struct Criteria {
    string kind;
    string style;
    int min_w = 0;
    int max_w = 1000;
    bool has_zone = false;
    int zone[4] = {0, 0, 0, 0};
    string sort = "id";
    bool desc = false;
    int top = 0;
};

Criteria parse_criteria(const map<string, string>& pairs) {
    static const vector<string> allowed = {"kind", "style", "minw", "maxw",
                                           "zone", "sort", "order", "top"};
    static const vector<string> sort_keys = {"id", "x", "y", "w", "area"};
    static const vector<string> orders = {"asc", "desc"};
    reject_extra(pairs, allowed);
    Criteria criteria;
    if (has_key(pairs, "kind")) {
        criteria.kind = decode_enum(pairs.at("kind"), kinds());
    }
    if (has_key(pairs, "style")) {
        criteria.style = decode_enum(pairs.at("style"), styles());
    }
    if (has_key(pairs, "minw")) {
        criteria.min_w = static_cast<int>(decode_int(pairs.at("minw"), 0, 1000));
    }
    if (has_key(pairs, "maxw")) {
        criteria.max_w = static_cast<int>(decode_int(pairs.at("maxw"), 0, 1000));
    }
    if (criteria.min_w > criteria.max_w) {
        throw Failure("BAD_ARG");
    }
    if (has_key(pairs, "zone")) {
        vector<i64> values;
        decode_ints(pairs.at("zone"), 4, values);
        if (values[0] < 0 || values[1] < 0 || values[2] > 1000 || values[3] > 1000) {
            throw Failure("BAD_ARG");
        }
        if (values[2] < values[0] || values[3] < values[1]) {
            throw Failure("BAD_ARG");
        }
        criteria.has_zone = true;
        for (int index = 0; index < 4; ++index) {
            criteria.zone[index] = static_cast<int>(values[index]);
        }
    }
    if (has_key(pairs, "sort")) {
        criteria.sort = decode_enum(pairs.at("sort"), sort_keys);
    }
    if (has_key(pairs, "order")) {
        criteria.desc = decode_enum(pairs.at("order"), orders) == "desc";
    }
    if (has_key(pairs, "top")) {
        criteria.top = static_cast<int>(decode_int(pairs.at("top"), 0, 1000));
    }
    return criteria;
}

bool matches(const Element& element, const Criteria& criteria) {
    if (!criteria.kind.empty() && element.kind != criteria.kind) {
        return false;
    }
    if (!criteria.style.empty() && element.style != criteria.style) {
        return false;
    }
    if (element.w < criteria.min_w || element.w > criteria.max_w) {
        return false;
    }
    if (criteria.has_zone) {
        if (element.x < criteria.zone[0] || element.y < criteria.zone[1]) {
            return false;
        }
        if (element.x + element.w > criteria.zone[2] ||
            element.y + element.h > criteria.zone[3]) {
            return false;
        }
    }
    return true;
}

i64 primary_value(const Element& element, const string& name) {
    if (name == "x") {
        return element.x;
    }
    if (name == "y") {
        return element.y;
    }
    if (name == "w") {
        return element.w;
    }
    if (name == "area") {
        return static_cast<i64>(element.w) * element.h;
    }
    return 0;
}

bool comes_before(const Element& left, const Element& right, const string& name, bool desc) {
    if (name != "id") {
        const i64 a_value = primary_value(left, name);
        const i64 b_value = primary_value(right, name);
        if (a_value != b_value) {
            const bool less = a_value < b_value;
            return desc ? !less : less;
        }
    } else if (left.eid != right.eid) {
        const bool less = left.eid < right.eid;
        return desc ? !less : less;
    }
    return left.eid < right.eid;
}

}  // namespace

vector<string> run_filter(const Registry& registry, const map<string, string>& pairs) {
    const Criteria criteria = parse_criteria(pairs);
    vector<Element> selected;
    for (const Element& element : registry.elements()) {
        if (matches(element, criteria)) {
            selected.push_back(element);
        }
    }
    const int matched = static_cast<int>(selected.size());
    const string sort_name = criteria.sort;
    const bool desc = criteria.desc;
    std::sort(selected.begin(), selected.end(),
              [&sort_name, desc](const Element& left, const Element& right) {
                  if (comes_before(left, right, sort_name, desc)) {
                      return true;
                  }
                  if (comes_before(right, left, sort_name, desc)) {
                      return false;
                  }
                  return false;
              });
    int shown_count = matched;
    if (criteria.top != 0 && criteria.top < matched) {
        shown_count = criteria.top;
    }
    vector<string> lines;
    lines.push_back("OK FILTER matched=" + std::to_string(matched) +
                    " shown=" + std::to_string(shown_count));
    for (int index = 0; index < shown_count; ++index) {
        const Element& element = selected[static_cast<std::size_t>(index)];
        lines.push_back("ROW " + element_fields(element) +
                        " area=" + std::to_string(box_area(element)));
    }
    return lines;
}

}  // namespace engine
