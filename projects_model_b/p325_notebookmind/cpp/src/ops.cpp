#include "common.hpp"
using namespace std;
using namespace engine;

static bool decode_fields(const vector<Field>& fields, const vector<string>& required,
                          const vector<string>& optional, map<string, string>& data,
                          string& error) {
    vector<string> allowed = required;
    allowed.insert(allowed.end(), optional.begin(), optional.end());
    if (!gather_fields(fields, allowed, data)) {
        error = err_line("SYNTAX");
        return false;
    }
    for (const string& key : required) {
        if (data.count(key) == 0) {
            error = err_line("ARG");
            return false;
        }
    }
    return true;
}

vector<string> OperationEngine::handle(const string& verb, const vector<Field>& fields) {
    if (verb == "NOTEBOOK") {
        return cmd_notebook(fields);
    }
    if (verb == "PAGE") {
        return cmd_page(fields);
    }
    if (verb == "IDEA") {
        return cmd_idea(fields);
    }
    if (verb == "UPDATE") {
        return cmd_update(fields);
    }
    if (verb == "REMOVE") {
        return cmd_remove(fields);
    }
    if (verb == "ROLLBACK") {
        return cmd_rollback(fields);
    }
    return {err_line("SYNTAX")};
}

i64 OperationEngine::page_total(const string& page_id) const {
    i64 total = 0;
    for (const Idea& idea : registry.page_ideas(page_id)) {
        total += idea.weight;
    }
    return total;
}

vector<string> OperationEngine::alert(const string& page_id, i64 before, i64 after) const {
    if (before < ALERT_THRESHOLD && ALERT_THRESHOLD <= after) {
        return {"ALERT page=" + page_id + " total=" + to_string(after)};
    }
    return {};
}

vector<string> OperationEngine::cmd_notebook(const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_fields(fields, {"id", "title", "color"}, {}, data, error)) {
        return {error};
    }
    if (!valid_id(data["id"]) || !valid_label(data["title"])) {
        return {err_line("ARG")};
    }
    if (!color_valid(data["color"])) {
        return {err_line("COLOR", "color=" + data["color"])};
    }
    if (registry.notebook(data["id"]) != nullptr) {
        return {err_line("DUP", "id=" + data["id"])};
    }
    if (registry.capacity_left("notebook") < 1) {
        return {err_line("LIMIT")};
    }
    journal.record("NOTEBOOK", registry);
    registry.add_notebook(build_notebook(data["id"], data["title"], data["color"]));
    return {"OK NOTEBOOK id=" + data["id"] + " color=" + data["color"]};
}

vector<string> OperationEngine::cmd_page(const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_fields(fields, {"id", "nb", "order", "title"}, {}, data, error)) {
        return {error};
    }
    i64 order = 0;
    if (!valid_id(data["id"]) || !valid_label(data["title"])) {
        return {err_line("ARG")};
    }
    if (parse_int(data["order"], order) != Status::Ok || !in_range(order, ORDER_MIN, ORDER_MAX)) {
        return {err_line("ARG")};
    }
    if (registry.notebook(data["nb"]) == nullptr) {
        return {err_line("NOTFOUND", "id=" + data["nb"])};
    }
    if (registry.page(data["id"]) != nullptr) {
        return {err_line("DUP", "id=" + data["id"])};
    }
    if (registry.capacity_left("page") < 1) {
        return {err_line("LIMIT")};
    }
    journal.record("PAGE", registry);
    registry.add_page(build_page(data["id"], data["nb"], order, data["title"]));
    return {"OK PAGE id=" + data["id"] + " nb=" + data["nb"] +
            " order=" + to_string(order)};
}

vector<string> OperationEngine::cmd_idea(const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_fields(fields, {"id", "page", "tool", "weight", "label", "color"},
                       {}, data, error)) {
        return {error};
    }
    i64 weight = 0;
    if (!valid_id(data["id"]) || !valid_label(data["label"])) {
        return {err_line("ARG")};
    }
    if (parse_int(data["weight"], weight) != Status::Ok ||
        !in_range(weight, WEIGHT_MIN, WEIGHT_MAX)) {
        return {err_line("ARG")};
    }
    if (!tool_valid(data["tool"])) {
        return {err_line("TOOL", "tool=" + data["tool"])};
    }
    if (!color_valid(data["color"])) {
        return {err_line("COLOR", "color=" + data["color"])};
    }
    const Page* page = registry.page(data["page"]);
    if (page == nullptr) {
        return {err_line("NOTFOUND", "id=" + data["page"])};
    }
    if (registry.idea(data["id"]) != nullptr) {
        return {err_line("DUP", "id=" + data["id"])};
    }
    if (static_cast<int>(registry.page_ideas(page->page_id).size()) >= PAGE_IDEA_CAP) {
        return {err_line("LIMIT")};
    }
    if (registry.capacity_left("idea") < 1) {
        return {err_line("LIMIT")};
    }
    const i64 before = page_total(page->page_id);
    journal.record("IDEA", registry);
    Idea idea = build_idea(data["id"], page->page_id, data["tool"], weight,
                           data["label"], data["color"]);
    registry.add_idea(idea);
    vector<string> lines = {"OK IDEA id=" + idea.idea_id + " page=" + page->page_id +
                            " weight=" + to_string(weight)};
    vector<string> alarms = alert(page->page_id, before, before + weight);
    lines.insert(lines.end(), alarms.begin(), alarms.end());
    return lines;
}

vector<string> OperationEngine::cmd_update(const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_fields(fields, {"id"}, {"weight", "label", "color", "tool"}, data, error)) {
        return {error};
    }
    if (data.size() == 1) {
        return {err_line("ARG")};
    }
    IdeaUpdate changes;
    if (data.count("weight") != 0) {
        i64 weight = 0;
        if (parse_int(data["weight"], weight) != Status::Ok ||
            !in_range(weight, WEIGHT_MIN, WEIGHT_MAX)) {
            return {err_line("ARG")};
        }
        changes.has_weight = true;
        changes.weight = weight;
    }
    if (data.count("label") != 0) {
        if (!valid_label(data["label"])) {
            return {err_line("ARG")};
        }
        changes.has_label = true;
        changes.label = data["label"];
    }
    if (data.count("color") != 0) {
        if (!color_valid(data["color"])) {
            return {err_line("COLOR", "color=" + data["color"])};
        }
        changes.has_color = true;
        changes.color = data["color"];
    }
    if (data.count("tool") != 0) {
        if (!tool_valid(data["tool"])) {
            return {err_line("TOOL", "tool=" + data["tool"])};
        }
        changes.has_tool = true;
        changes.tool = data["tool"];
    }
    const Idea* found = registry.idea(data["id"]);
    if (found == nullptr) {
        return {err_line("NOTFOUND", "id=" + data["id"])};
    }
    const Idea original = *found;
    const i64 before = page_total(original.page_id);
    journal.record("UPDATE", registry);
    const Idea updated = with_updates(original, changes);
    registry.ideas[original.idea_id] = updated;
    const i64 delta = updated.weight - original.weight;
    const i64 after = before + delta;
    vector<string> lines = {"OK UPDATE id=" + updated.idea_id + " weight=" +
                            to_string(updated.weight) + " delta=" + to_string(delta)};
    vector<string> alarms = alert(original.page_id, before, after);
    lines.insert(lines.end(), alarms.begin(), alarms.end());
    return lines;
}

vector<string> OperationEngine::cmd_remove(const vector<Field>& fields) {
    map<string, string> data;
    if (!gather_fields(fields, {"idea", "page", "notebook"}, data)) {
        return {err_line("SYNTAX")};
    }
    vector<string> present;
    for (const string& kind : {"idea", "page", "notebook"}) {
        if (data.count(kind) != 0) {
            present.push_back(kind);
        }
    }
    if (present.size() != 1) {
        return {err_line("ARG")};
    }
    const string kind = present[0];
    const string target = data[kind];
    if (!valid_id(target)) {
        return {err_line("ARG")};
    }
    bool found = false;
    if (kind == "idea") {
        found = registry.idea(target) != nullptr;
    } else if (kind == "page") {
        found = registry.page(target) != nullptr;
    } else {
        found = registry.notebook(target) != nullptr;
    }
    if (!found) {
        return {err_line("NOTFOUND", "id=" + target)};
    }
    journal.record("REMOVE", registry);
    int removed = 0;
    if (kind == "idea") {
        removed = registry.remove_idea(target);
    } else if (kind == "page") {
        removed = registry.remove_page(target);
    } else {
        removed = registry.remove_notebook(target);
    }
    return {"OK REMOVE kind=" + kind + " id=" + target + " items=" + to_string(removed)};
}

vector<string> OperationEngine::cmd_rollback(const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_fields(fields, {"steps"}, {}, data, error)) {
        return {error};
    }
    i64 steps = 0;
    if (parse_int(data["steps"], steps) != Status::Ok || steps < 1) {
        return {err_line("ARG")};
    }
    Registry restored;
    if (!journal.rollback(static_cast<int>(steps), restored)) {
        return {err_line("STATE")};
    }
    registry = restored;
    return {"OK ROLLBACK steps=" + to_string(steps) + " seq=" + to_string(restored.seq) +
            " history=" + to_string(journal.depth())};
}
