#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::add(const Fields &fields) const {
    Item item = buildItem(fields);
    if (registry.has(item.id)) {
        throw ProtocolError(Status::Dup);
    }
    journal.record(registry.snapshot());
    registry.add(item);
    return {"OK ADD id=" + item.id + " size=" + to_string(registry.size())};
}

vector<string> OperationEngine::update(const Fields &fields) const {
    allowedKeys(fields, {"id", "qty", "cents", "priority"});
    string id = requireId(fields);
    Item changed = updateItem(registry.get(id), fields);
    journal.record(registry.snapshot());
    registry.put(changed);
    return {"OK UPDATE id=" + id + " size=" + to_string(registry.size())};
}

vector<string> OperationEngine::remove(const Fields &fields) const {
    allowedKeys(fields, {"id"});
    string id = requireId(fields);
    registry.get(id);
    journal.record(registry.snapshot());
    registry.remove(id);
    return {"OK REMOVE id=" + id + " size=" + to_string(registry.size())};
}

vector<string> OperationEngine::plan(const Fields &fields) const {
    allowedKeys(fields, {"budget"});
    i64 budget = decodeInt(fields, "budget", 0);
    if (budget < 0 || budget > 1000000) {
        throw ProtocolError(Status::BadArg);
    }
    PlanResult plan = planCandidates(registry.list(), budget);
    string ids;
    for (size_t index = 0; index < plan.selected.size(); index += 1) {
        if (index > 0) {
            ids += ",";
        }
        ids += plan.selected[index].id;
    }
    if (ids.empty()) {
        ids = "-";
    }
    return {"PLAN count=" + to_string(plan.selected.size()) +
            " spend=" + to_string(plan.spend) + " value=" + to_string(plan.value) +
            " ids=" + ids};
}

vector<string> OperationEngine::filter(const Fields &fields) const {
    allowedKeys(fields, {"cat", "minp", "maxp"});
    string cat;
    bool hasCat = hasField(fields, "cat");
    if (hasCat) {
        cat = fieldToken(fields, "cat");
    }
    i64 low = decodeInt(fields, "minp", 0);
    i64 high = decodeInt(fields, "maxp", 100);
    if (low < 0 || high > 100 || low > high) {
        throw ProtocolError(Status::BadArg);
    }
    vector<Item> rows = filterItems(registry.list(), cat, low, high);
    i64 spend = 0;
    i64 value = 0;
    for (const Item &item : rows) {
        spend += item.spend();
        value += item.value();
    }
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(rows.size()) +
                    " spend=" + to_string(spend) + " value=" + to_string(value));
    for (const Item &item : rows) {
        lines.push_back("ITEM id=" + item.id + " cat=" + item.cat +
                        " qty=" + to_string(item.qty) +
                        " cents=" + to_string(item.cents) +
                        " priority=" + to_string(item.priority));
    }
    return lines;
}

vector<string> OperationEngine::report() const {
    return reportLines(registry);
}

vector<string> OperationEngine::rollback(const Fields &fields) const {
    allowedKeys(fields, {"steps"});
    i64 steps = decodeInt(fields, "steps", 1);
    if (steps < 1 || steps > 32) {
        throw ProtocolError(Status::BadArg);
    }
    pair<unordered_map<string, Item>, int> result = journal.rollback(steps);
    registry.restore(result.first);
    return {"ROLLBACK steps=" + to_string(result.second) +
            " size=" + to_string(journal.size())};
}
