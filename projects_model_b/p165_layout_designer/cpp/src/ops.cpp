#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::commit(const string &label) {
    journal_.record(label, registry_.state());
}

string OperationEngine::register_element(const Fields &fields) {
    Element element = build_element(fields);
    if (registry_.contains(element.eid)) fail(Status::IdExists);
    commit("register");
    registry_.add(element);
    return "OK REGISTER id=" + element.eid;
}

string OperationEngine::update(const Fields &fields) {
    if (fields.count("id") == 0) fail(Status::BadArg);
    string eid = parse_id(fields.at("id"));
    const Element *current = registry_.get(eid);
    if (current == nullptr) fail(Status::NotFound);
    Fields rest;
    for (const auto &entry : fields) {
        if (entry.first != "id") rest[entry.first] = entry.second;
    }
    Element updated = update_element(*current, rest);
    commit("update");
    registry_.add(updated);
    return "OK UPDATE id=" + eid;
}

string OperationEngine::remove(const Fields &fields) {
    check_keys(fields, {"id"});
    string eid = parse_id(fields.at("id"));
    if (!registry_.contains(eid)) fail(Status::NotFound);
    commit("remove");
    registry_.remove(eid);
    return "OK REMOVE id=" + eid;
}

vector<Element> OperationEngine::select(const Target &target) const {
    if (target.scope == "all") return registry_.all();
    if (target.scope == "kind") {
        vector<Element> selected;
        for (const Element &element : registry_.all()) {
            if (element.kind == target.operand) selected.push_back(element);
        }
        return selected;
    }
    const Element *item = registry_.get(target.operand);
    return item == nullptr ? vector<Element>{} : vector<Element>{*item};
}

string OperationEngine::align(const Fields &fields) {
    check_keys(fields, {"target", "axis", "mode"});
    Target target = parse_target(fields.at("target"));
    string axis = fields.at("axis");
    string mode = fields.at("mode");
    if (axis != "left" && axis != "right" && axis != "top" && axis != "bottom") {
        fail(Status::BadArg);
    }
    if (mode != "min" && mode != "max" && mode != "mean") fail(Status::BadArg);
    vector<Element> selected = select(target);
    if (selected.empty()) fail(Status::Empty);
    vector<i64> edges;
    for (const Element &element : selected) {
        if (axis == "left") edges.push_back(element.x);
        else if (axis == "right") edges.push_back(element.right());
        else if (axis == "top") edges.push_back(element.y);
        else edges.push_back(element.bottom());
    }
    i64 value = edges.front();
    if (mode == "min") {
        value = *min_element(edges.begin(), edges.end());
    } else if (mode == "max") {
        value = *max_element(edges.begin(), edges.end());
    } else {
        i64 total = 0;
        for (i64 edge : edges) total += edge;
        value = total / static_cast<i64>(edges.size());
    }
    vector<Element> replacements;
    for (const Element &element : selected) {
        Element next = element;
        if (axis == "left") next.x = value;
        else if (axis == "right") next.x = value - element.w;
        else if (axis == "top") next.y = value;
        else next.y = value - element.h;
        if (next.x < 0 || next.x > 9999 || next.y < 0 || next.y > 9999) {
            fail(Status::Range);
        }
        replacements.push_back(next);
    }
    commit("align");
    for (const Element &element : replacements) registry_.add(element);
    return "OK ALIGN target=" + fields.at("target") + " axis=" + axis + " mode=" + mode +
           " moved=" + to_string(replacements.size()) + " value=" + to_string(value);
}

string OperationEngine::rollback(const Fields &fields) {
    check_keys(fields, {"steps"});
    i64 steps = parse_int(fields.at("steps"));
    if (steps < 1) fail(Status::BadArg);
    int depth = journal_.rollback(steps, registry_);
    if (depth < 1) fail(Status::Range);
    return "OK ROLLBACK steps=" + to_string(steps) + " count=" + to_string(depth);
}

} // namespace engine
