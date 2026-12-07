#include "common.hpp"

using namespace std;

namespace engine {
namespace {
int compareNumber(i64 left, i64 right) {
    return left < right ? -1 : left > right ? 1 : 0;
}

int compareText(const string& left, const string& right) {
    return left < right ? -1 : left > right ? 1 : 0;
}
}

bool compareUnits(const Unit& left, const Unit& right, const string& mode) {
    int result = 0;
    if (mode == "id") {
        return compareText(left.uid, right.uid) < 0;
    }
    if (mode == "power") {
        result = compareNumber(right.power, left.power);
        if (result == 0) {
            result = compareNumber(right.supply, left.supply);
        }
    } else if (mode == "supply") {
        result = compareNumber(right.supply, left.supply);
        if (result == 0) {
            result = compareNumber(right.power, left.power);
        }
    } else if (mode == "x") {
        result = compareNumber(left.x, right.x);
        if (result == 0) {
            result = compareNumber(left.y, right.y);
        }
    } else {
        result = compareNumber(left.y, right.y);
        if (result == 0) {
            result = compareNumber(left.x, right.x);
        }
    }
    if (result == 0 && mode != "x" && mode != "y") {
        result = compareNumber(left.x, right.x);
    }
    if (result == 0 && mode != "y") {
        result = compareNumber(left.y, right.y);
    }
    if (result == 0 && (mode == "x" || mode == "y")) {
        result = compareNumber(right.power, left.power);
    }
    if (result == 0 && (mode == "x" || mode == "y")) {
        result = compareNumber(right.supply, left.supply);
    }
    if (result == 0) {
        result = compareText(left.uid, right.uid);
    }
    return result < 0;
}

vector<string> SearchService::filter(const Repository& repo,
                                     const Fields& fields) const {
    lex::requireFields(fields, {"faction"});
    string faction = lex::parseToken(fields.at("faction"));
    if (faction != "A" && faction != "B") {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    i64 minPower = lex::optionalInt(fields, "min_power", 0, 0, 1000);
    string status = lex::optionalToken(fields, "status", "ACTIVE",
                                       {"ANY", "ACTIVE", "ROUTED"});
    string mode = lex::optionalToken(fields, "sort", "power",
                                     {"power", "supply", "x", "y", "id"});
    i64 limit = lex::optionalInt(fields, "limit", 5, 1, 50);
    vector<Unit> selected;
    for (const Unit& unit : repo.allUnits()) {
        if (unit.faction != faction[0] || unit.power < minPower) {
            continue;
        }
        if (status != "ANY" && status != dom::statusName(unit.status)) {
            continue;
        }
        selected.push_back(unit);
    }
    sort(selected.begin(), selected.end(), [&mode](const Unit& left,
                                                   const Unit& right) {
        return compareUnits(left, right, mode);
    });
    size_t shown = selected.size();
    if (static_cast<i64>(shown) > limit) {
        shown = static_cast<size_t>(limit);
    }
    vector<string> lines = {
        "RESULT count=" + to_string(selected.size()) +
        " shown=" + to_string(shown)
    };
    for (size_t index = 0; index < shown; ++index) {
        lines.push_back(dom::unitLine(selected[index]));
    }
    return lines;
}
}
