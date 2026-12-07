#include "app.hpp"

std::string formatUnit(const Unit &unit) {
    std::string out = "UNIT ";
    out += unit.uid;
    out += " ";
    out += unit.name;
    out += " ";
    out += unit.kind;
    out += " ";
    out += std::to_string(unit.power);
    out += " ";
    out += std::to_string(unit.cost);
    out += " ";
    out += unit.status;
    return out;
}

std::vector<std::string> opList(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() > 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string kind = "";
    if (args.size() == 1) {
        kind = args[0];
        if (!kindOk(kind)) {
            lines.push_back("ERR ARG");
            return lines;
        }
    }
    std::vector<Unit> rows;
    std::vector<std::string> keys = store.ids();
    for (size_t i = 0; i < keys.size(); i += 1) {
        Unit *unit = store.get(keys[i]);
        if (unit->status == "RETIRED") {
            continue;
        }
        if (!kind.empty() && unit->kind != kind) {
            continue;
        }
        rows.push_back(*unit);
    }
    if (rows.empty()) {
        lines.push_back("EMPTY");
        return lines;
    }
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(formatUnit(rows[i]));
    }
    return lines;
}

std::vector<std::string> opQuery(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    Unit *unit = store.get(args[0]);
    if (unit == NULL) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    lines.push_back(formatUnit(*unit));
    return lines;
}
