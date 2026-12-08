#include "common.hpp"

namespace engine {

namespace {

bool isOneOf(const std::string &value, std::initializer_list<std::string> choices) {
    for (const auto &choice : choices) {
        if (value == choice) {
            return true;
        }
    }
    return false;
}

i64 sortValue(const Task &task, const std::string &field) {
    if (field == "prio") {
        return task.prio;
    }
    if (field == "dur") {
        return task.dur;
    }
    if (field == "deadline") {
        return task.deadline;
    }
    return task.start;
}

std::string renderStatus(const Task &task) {
    return task.status() == TaskStatus::Scheduled ? "SCHEDULED" : "UNSCHEDULED";
}

}  // namespace

FilterSpec buildFilter(const Args &args) {
    requireKeys(args, {}, {"field", "op", "value", "status", "sort", "order", "limit"});
    FilterSpec spec;
    size_t predicateParts = args.count("field") + args.count("op") + args.count("value");
    if (predicateParts != 0 && predicateParts != 3) {
        throw ProtocolError("SYNTAX");
    }
    if (predicateParts == 3) {
        if (!isOneOf(args.at("field"), {"prio", "dur", "deadline", "start"}) ||
            !isOneOf(args.at("op"), {"lt", "lte", "eq", "gte", "gt"})) {
            throw ProtocolError("SYNTAX");
        }
        spec.hasPredicate = true;
        spec.field = args.at("field");
        spec.op = args.at("op");
        spec.value = parseInt(args.at("value"));
    }
    if (args.count("status")) {
        if (!isOneOf(args.at("status"), {"ALL", "SCHEDULED", "UNSCHEDULED"})) {
            throw ProtocolError("SYNTAX");
        }
        spec.status = args.at("status");
    }
    if (args.count("sort")) {
        if (!isOneOf(args.at("sort"), {"id", "prio", "dur", "deadline", "start"})) {
            throw ProtocolError("SYNTAX");
        }
        spec.sort = args.at("sort");
    }
    if (args.count("order")) {
        if (!isOneOf(args.at("order"), {"asc", "desc"})) {
            throw ProtocolError("SYNTAX");
        }
        spec.order = args.at("order");
    }
    if (args.count("limit")) {
        spec.hasLimit = true;
        spec.limit = parseInt(args.at("limit"));
        if (spec.limit < 1 || spec.limit > 1000) {
            throw ProtocolError("RANGE");
        }
    }
    return spec;
}

bool filterMatches(i64 value, const std::string &op, i64 target) {
    if (op == "lt") {
        return value < target;
    }
    if (op == "lte") {
        return value <= target;
    }
    if (op == "eq") {
        return value == target;
    }
    if (op == "gte") {
        return value >= target;
    }
    return value > target;
}

std::vector<Task> applyFilter(std::vector<Task> tasks, const FilterSpec &spec) {
    std::vector<Task> chosen;
    for (const Task &task : tasks) {
        if (spec.status != "ALL" && renderStatus(task) != spec.status) {
            continue;
        }
        if (spec.hasPredicate) {
            i64 value = sortValue(task, spec.field);
            if (!filterMatches(value, spec.op, spec.value)) {
                continue;
            }
        }
        chosen.push_back(task);
    }
    std::sort(chosen.begin(), chosen.end(), [&spec](const Task &left, const Task &right) {
        if (spec.sort == "id") {
            return spec.order == "asc" ? left.id < right.id : left.id > right.id;
        }
        i64 lv = sortValue(left, spec.sort);
        i64 rv = sortValue(right, spec.sort);
        if (lv != rv) {
            return spec.order == "asc" ? lv < rv : lv > rv;
        }
        return left.id < right.id;
    });
    if (spec.hasLimit && static_cast<i64>(chosen.size()) > spec.limit) {
        chosen.resize(static_cast<size_t>(spec.limit));
    }
    return chosen;
}

}  // namespace engine
