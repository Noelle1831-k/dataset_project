#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 read_bound(const Fields &fields, const string &key, i64 fallback, i64 ceiling) {
    if (fields.count(key) == 0) return fallback;
    i64 value = parse_int(fields.at(key));
    if (value < 0 || value > ceiling) fail(Status::BadArg);
    return value;
}

} // namespace

namespace engine {

FilterPlan decode_filter(const Fields &fields) {
    check_keys(fields, {}, {"kind", "minw", "maxw", "minarea", "maxarea", "sort", "top"});
    FilterPlan plan;
    if (fields.count("kind")) {
        plan.kind = fields.at("kind");
        if (plan.kind != "all" && plan.kind != "box" && plan.kind != "text" &&
            plan.kind != "image") {
            fail(Status::BadArg);
        }
    }
    plan.minw = read_bound(fields, "minw", 0, 9999);
    plan.maxw = read_bound(fields, "maxw", 9999, 9999);
    plan.minarea = read_bound(fields, "minarea", 0, 99999999);
    plan.maxarea = read_bound(fields, "maxarea", 99999999, 99999999);
    if (plan.minw > plan.maxw || plan.minarea > plan.maxarea) fail(Status::BadArg);
    if (fields.count("top")) {
        plan.top = read_bound(fields, "top", 0, 100000);
        plan.has_top = true;
    }
    if (fields.count("sort")) {
        plan.sort_key = fields.at("sort");
        if (plan.sort_key != "id" && plan.sort_key != "x" && plan.sort_key != "y" &&
            plan.sort_key != "area" && plan.sort_key != "layer") {
            fail(Status::BadArg);
        }
    }
    return plan;
}

vector<Element> apply_filter(const vector<Element> &elements, const FilterPlan &plan) {
    vector<Element> selected;
    for (const Element &item : elements) {
        if (plan.kind != "all" && item.kind != plan.kind) continue;
        if (item.w < plan.minw || item.w > plan.maxw) continue;
        if (item.area() < plan.minarea || item.area() > plan.maxarea) continue;
        selected.push_back(item);
    }
    sort(selected.begin(), selected.end(), [&plan](const Element &left, const Element &right) {
        if (plan.sort_key == "id") {
            if (left.eid != right.eid) return left.eid < right.eid;
            return false;
        }
        i64 left_key = plan.sort_key == "area" ? left.area() : 0;
        i64 right_key = plan.sort_key == "area" ? right.area() : 0;
        if (plan.sort_key == "x") {
            left_key = left.x;
            right_key = right.x;
        } else if (plan.sort_key == "y") {
            left_key = left.y;
            right_key = right.y;
        } else if (plan.sort_key == "layer") {
            left_key = left.layer;
            right_key = right.layer;
        }
        if (left_key != right_key) return left_key < right_key;
        return left.eid < right.eid;
    });
    if (plan.has_top && static_cast<i64>(selected.size()) > plan.top) {
        selected.resize(static_cast<size_t>(plan.top));
    }
    return selected;
}

i64 count_overlaps(const vector<Element> &elements) {
    i64 pairs = 0;
    for (size_t left = 0; left < elements.size(); ++left) {
        for (size_t right = left + 1; right < elements.size(); ++right) {
            if (overlap_area(elements[left], elements[right]) > 0) ++pairs;
        }
    }
    return pairs;
}

} // namespace engine
