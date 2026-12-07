#include "common.hpp"

using namespace std;

namespace engine {

namespace {

struct Predicate {
    string field;
    string op;
    i64 number = 0;
    string text;
};

bool compareNumber(i64 actual, const string &op, i64 expected) {
    if (op == "=") {
        return actual == expected;
    }
    if (op == ">") {
        return actual > expected;
    }
    if (op == ">=") {
        return actual >= expected;
    }
    if (op == "<") {
        return actual < expected;
    }
    return actual <= expected;
}

string buildPredicate(const string &token, Predicate &predicate) {
    string field;
    string op;
    string value;
    if (!lexSplitPredicate(token, field, op, value)) {
        return "BAD_ARG";
    }
    predicate.field = field;
    predicate.op = op;
    if (field == "risk") {
        i64 parsed = 0;
        if (!lexParseInt(value, 0, kMaxRisk, parsed)) {
            return "BAD_RISK";
        }
        predicate.number = parsed;
        return "";
    }
    if (field == "category") {
        if (op != "=") {
            return "BAD_OP";
        }
        if (!domValidCategory(value)) {
            return "BAD_CATEGORY";
        }
        predicate.text = value;
        return "";
    }
    if (field == "status") {
        if (op != "=") {
            return "BAD_OP";
        }
        if (!domValidStatus(value)) {
            return "BAD_STATUS";
        }
        predicate.text = value;
        return "";
    }
    return "BAD_FIELD";
}

bool matches(const Entity &entity, bool active, const Predicate &predicate) {
    if (!active) {
        return true;
    }
    if (predicate.field == "risk") {
        return compareNumber(entity.risk, predicate.op, predicate.number);
    }
    if (predicate.field == "category") {
        return entity.category == predicate.text;
    }
    return entity.status == predicate.text;
}

}  // namespace

Result srchFilter(const Registry &registry, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return resErr("SYNTAX");
    }
    Predicate predicate;
    bool active = tokens.size() == 2;
    if (active) {
        string problem = buildPredicate(tokens[1], predicate);
        if (!problem.empty()) {
            return resErr(problem);
        }
    }
    vector<Entity> items;
    for (const Entity &entity : registry.all()) {
        if (matches(entity, active, predicate)) {
            items.push_back(entity);
        }
    }
    sort(items.begin(), items.end(), [](const Entity &left, const Entity &right) {
        if (left.risk != right.risk) {
            return left.risk > right.risk;
        }
        return left.scanId < right.scanId;
    });
    Result result;
    for (const Entity &entity : items) {
        result.lines.push_back("REC " + entity.scanId + " " + entity.target + " " +
                               to_string(entity.risk) + " " + entity.status + " " +
                               to_string(domThreat(entity.risk, entity.category)) +
                               " " + domSeverity(entity.risk));
    }
    result.lines.push_back("TOTAL " + to_string(items.size()));
    return result;
}

Result srchLeaderboard(const Registry &registry, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return resErr("SYNTAX");
    }
    i64 limit = 10;
    if (tokens.size() == 2 && !lexParseInt(tokens[1], 1, 50, limit)) {
        return resErr("BAD_K");
    }
    vector<Entity> items = registry.all();
    sort(items.begin(), items.end(), [](const Entity &left, const Entity &right) {
        i64 leftThreat = domThreat(left.risk, left.category);
        i64 rightThreat = domThreat(right.risk, right.category);
        if (leftThreat != rightThreat) {
            return leftThreat > rightThreat;
        }
        if (left.risk != right.risk) {
            return left.risk > right.risk;
        }
        return left.scanId < right.scanId;
    });
    i64 shown = min<i64>(limit, static_cast<i64>(items.size()));
    Result result;
    result.lines.push_back("LEADERBOARD n=" + to_string(shown));
    for (i64 index = 0; index < shown; index += 1) {
        const Entity &entity = items[static_cast<size_t>(index)];
        result.lines.push_back("RANK " + to_string(index + 1) + " " +
                               entity.scanId + " " +
                               to_string(domThreat(entity.risk, entity.category)) +
                               " " + domSeverity(entity.risk));
    }
    return result;
}

}  // namespace engine
