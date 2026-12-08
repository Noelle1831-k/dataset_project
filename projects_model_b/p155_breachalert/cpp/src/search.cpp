#include "common.hpp"

namespace engine {
namespace {

bool string_field(const std::string &key) {
    return key == "id" || key == "asset" || key == "category" ||
           key == "status";
}

bool numeric_field(const std::string &key) {
    return key == "severity" || key == "confidence" || key == "score" ||
           key == "alert";
}

i64 value_of(const Finding &finding, const std::string &key) {
    if (key == "id") {
        return 0;
    }
    if (key == "severity") {
        return finding.severity;
    }
    if (key == "confidence") {
        return finding.confidence;
    }
    if (key == "score") {
        return finding.score;
    }
    return finding.alert;
}

std::string text_of(const Finding &finding, const std::string &key) {
    if (key == "id") {
        return finding.ident;
    }
    if (key == "asset") {
        return finding.asset;
    }
    if (key == "category") {
        return finding.category;
    }
    return finding.status;
}

}  // namespace

bool parse_filters(const std::vector<std::string> &tokens,
                   std::vector<FilterPredicate> &predicates,
                   std::string &error) {
    if (tokens.size() > 4) {
        error = "ARG";
        return false;
    }
    for (const auto &token : tokens) {
        const auto parsed = parse_filter(token);
        if (!parsed) {
            error = "ARG";
            return false;
        }
        FilterPredicate predicate = *parsed;
        if (!string_field(predicate.key) && !numeric_field(predicate.key)) {
            error = "FIELD";
            return false;
        }
        if (string_field(predicate.key)) {
            if (predicate.op != "=") {
                error = "ARG";
                return false;
            }
        } else {
            const auto number = parse_int(predicate.text);
            if (!number) {
                error = "ARG";
                return false;
            }
            predicate.numeric = *number;
        }
        predicates.push_back(predicate);
    }
    return true;
}

bool matches(const Finding &finding,
             const std::vector<FilterPredicate> &predicates) {
    for (const auto &predicate : predicates) {
        if (string_field(predicate.key)) {
            const std::string actual = text_of(finding, predicate.key);
            if (predicate.op == "=" && actual != predicate.text) {
                return false;
            }
            continue;
        }
        const i64 actual = value_of(finding, predicate.key);
        if (predicate.op == "=" && actual != predicate.numeric) {
            return false;
        }
        if (predicate.op == ">=" && actual < predicate.numeric) {
            return false;
        }
        if (predicate.op == "<=" && actual > predicate.numeric) {
            return false;
        }
        if (predicate.op == ">" && actual <= predicate.numeric) {
            return false;
        }
        if (predicate.op == "<" && actual >= predicate.numeric) {
            return false;
        }
    }
    return true;
}

std::vector<Finding> filter_findings(
    const Registry &registry, const std::vector<FilterPredicate> &predicates) {
    const std::vector<Finding> items = registry.sorted_items();
    std::vector<Finding> rows;
    for (const auto &finding : items) {
        if (matches(finding, predicates)) {
            rows.push_back(finding);
        }
    }
    return rows;
}

std::vector<Finding> leaderboard(const Registry &registry, i64 top) {
    std::vector<Finding> ranked = registry.sorted_items();
    std::sort(ranked.begin(), ranked.end(), [](const Finding &left, const Finding &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.severity != right.severity) {
            return left.severity > right.severity;
        }
        return left.ident < right.ident;
    });
    const std::size_t amount = static_cast<std::size_t>(top);
    if (ranked.size() > amount) {
        ranked.resize(amount);
    }
    return ranked;
}

}  // namespace engine
