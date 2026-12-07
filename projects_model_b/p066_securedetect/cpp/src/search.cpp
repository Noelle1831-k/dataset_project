#include "common.hpp"
using namespace std;
using namespace engine;

struct Predicate {
    string field;
    string text;
    i64 number = 0;
};

static Predicate parse_pair(const string& field, const string& value) {
    Predicate predicate;
    predicate.field = field;
    if (field == "category") {
        predicate.text = upper_copy(parse_word(value));
    } else if (field == "status") {
        predicate.text = parse_status(value);
    } else if (field == "severity") {
        predicate.number = parse_integer(value, 1, 5);
    } else if (field == "source") {
        predicate.text = lower_copy(parse_word(value));
    } else if (field == "alert") {
        predicate.number = parse_integer(value, 0, 1);
    } else {
        throw ProtocolError{"VALUE"};
    }
    return predicate;
}

static bool matches(const Threat& threat, const vector<Predicate>& predicates) {
    for (const Predicate& predicate : predicates) {
        if (predicate.field == "category" && threat.category != predicate.text) {
            return false;
        }
        if (predicate.field == "status" && threat.status != predicate.text) {
            return false;
        }
        if (predicate.field == "severity" && threat.severity != predicate.number) {
            return false;
        }
        if (predicate.field == "source" && threat.source != predicate.text) {
            return false;
        }
        if (predicate.field == "alert" && (threat.alert() ? 1 : 0) != predicate.number) {
            return false;
        }
        if (predicate.field == "min_score" && threat.score() < predicate.number) {
            return false;
        }
        if (predicate.field == "max_score" && threat.score() > predicate.number) {
            return false;
        }
    }
    return true;
}

vector<Threat> engine::apply_filter(const Registry& registry, const Args& args) {
    check_args(args, {"field", "value", "min_score", "max_score", "status", "category", "severity"}, {});
    const bool has_field = contains_key(args, "field");
    const bool has_value = contains_key(args, "value");
    if (has_field != has_value) {
        throw ProtocolError{"ARG_MISSING"};
    }
    vector<Predicate> predicates;
    if (has_field) {
        const string field = lower_copy(args.at("field"));
        if (field != "category" && field != "status" && field != "severity" &&
            field != "source" && field != "alert") {
            throw ProtocolError{"VALUE"};
        }
        for (const string& explicit_key : {"category", "status", "severity"}) {
            if (field == explicit_key && contains_key(args, explicit_key)) {
                throw ProtocolError{"FILTER_CONFLICT"};
            }
        }
        predicates.push_back(parse_pair(field, args.at("value")));
    }
    if (contains_key(args, "category")) {
        Predicate predicate{"category", upper_copy(parse_word(args.at("category"))), 0};
        predicates.push_back(predicate);
    }
    if (contains_key(args, "status")) {
        Predicate predicate{"status", parse_status(args.at("status")), 0};
        predicates.push_back(predicate);
    }
    if (contains_key(args, "severity")) {
        Predicate predicate{"severity", "", parse_integer(args.at("severity"), 1, 5)};
        predicates.push_back(predicate);
    }
    if (contains_key(args, "min_score")) {
        Predicate predicate{"min_score", "", parse_integer(args.at("min_score"), 0, 20000)};
        predicates.push_back(predicate);
    }
    if (contains_key(args, "max_score")) {
        Predicate predicate{"max_score", "", parse_integer(args.at("max_score"), 0, 20000)};
        predicates.push_back(predicate);
    }
    i64 low = 0;
    i64 high = 20000;
    for (const Predicate& predicate : predicates) {
        if (predicate.field == "min_score") {
            low = predicate.number;
        }
        if (predicate.field == "max_score") {
            high = predicate.number;
        }
    }
    if (low > high) {
        throw ProtocolError{"RANGE"};
    }
    vector<Threat> rows;
    for (const Threat& threat : registry.ordered()) {
        if (matches(threat, predicates)) {
            rows.push_back(threat);
        }
    }
    return rows;
}

vector<Threat> engine::leaderboard(const Registry& registry, const Args& args, i64& limit) {
    check_args(args, {"n", "status", "category"}, {"n"});
    limit = parse_integer(args.at("n"), 1, 100);
    vector<Predicate> predicates;
    if (contains_key(args, "status")) {
        Predicate predicate{"status", parse_status(args.at("status")), 0};
        predicates.push_back(predicate);
    }
    if (contains_key(args, "category")) {
        Predicate predicate{"category", upper_copy(parse_word(args.at("category"))), 0};
        predicates.push_back(predicate);
    }
    vector<Threat> candidates;
    for (const Threat& threat : registry.ordered()) {
        if (matches(threat, predicates)) {
            candidates.push_back(threat);
        }
    }
    sort(candidates.begin(), candidates.end(), [](const Threat& left, const Threat& right) {
        if (left.score() != right.score()) {
            return left.score() > right.score();
        }
        return left.ident < right.ident;
    });
    if (static_cast<i64>(candidates.size()) > limit) {
        candidates.resize(static_cast<size_t>(limit));
    }
    return candidates;
}
