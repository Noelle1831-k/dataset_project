#include "common.hpp"

namespace engine {

bool build_criteria(const std::unordered_map<std::string, std::string> &fields, Criteria &out) {
    out = Criteria{};
    std::vector<std::string> difficulties = {"all"};
    difficulties.insert(difficulties.end(), DIFFICULTIES.begin(), DIFFICULTIES.end());
    std::vector<std::string> statuses = {"all"};
    statuses.insert(statuses.end(), STATUSES.begin(), STATUSES.end());
    if (fields.find("difficulty") != fields.end() &&
        !decode_choice(fields.at("difficulty"), difficulties, out.difficulty)) return false;
    if (fields.find("status") != fields.end() &&
        !decode_choice(fields.at("status"), statuses, out.status)) return false;
    i64 value = 0;
    if (fields.find("min") != fields.end() &&
        !decode_int(fields.at("min"), 0, 1000000, value)) return false;
    if (fields.find("min") != fields.end()) out.min_score = value;
    if (fields.find("max") != fields.end() &&
        !decode_int(fields.at("max"), 0, 1000000, value)) return false;
    if (fields.find("max") != fields.end()) out.max_score = value;
    if (out.min_score > out.max_score) return false;
    if (fields.find("top") != fields.end() &&
        !decode_int(fields.at("top"), 1, 100, value)) return false;
    if (fields.find("top") != fields.end()) out.top = static_cast<int>(value);
    std::vector<std::string> sorts = {"score", "weighted", "moves", "id"};
    if (fields.find("sort") != fields.end() &&
        !decode_choice(fields.at("sort"), sorts, out.sort)) return false;
    std::vector<std::string> orders = {"asc", "desc"};
    if (fields.find("order") != fields.end() &&
        !decode_choice(fields.at("order"), orders, out.order)) return false;
    return true;
}

bool predicate(const Challenge &challenge, const Criteria &criteria) {
    if (criteria.difficulty != "all" && challenge.difficulty != criteria.difficulty) return false;
    if (criteria.status != "all" && challenge.status != criteria.status) return false;
    return challenge.score >= criteria.min_score && challenge.score <= criteria.max_score;
}

static int compare_text(const std::string &left, const std::string &right) {
    return left < right ? -1 : (left > right ? 1 : 0);
}

static bool before(const Challenge &left, const Challenge &right, const Criteria &criteria) {
    const bool descending = criteria.order == "desc";
    if (criteria.sort == "id") {
        const int order = compare_text(left.cid, right.cid);
        return descending ? order > 0 : order < 0;
    }
    int first_left = 0;
    int first_right = 0;
    if (criteria.sort == "moves") {
        first_left = left.moves;
        first_right = right.moves;
    } else if (criteria.sort == "score") {
        first_left = left.score;
        first_right = right.score;
    } else {
        first_left = weighted_of(left);
        first_right = weighted_of(right);
    }
    if (first_left != first_right) return descending ? first_left > first_right : first_left < first_right;
    if (criteria.sort == "moves") {
        if (weighted_of(left) != weighted_of(right)) return weighted_of(left) > weighted_of(right);
    } else if (left.moves != right.moves) {
        return left.moves < right.moves;
    }
    return compare_text(left.cid, right.cid) < 0;
}

std::vector<Challenge> run_query(const std::vector<Challenge> &items, const Criteria &criteria) {
    std::vector<Challenge> rows;
    for (const Challenge &item : items) {
        if (predicate(item, criteria)) rows.push_back(item);
    }
    std::sort(rows.begin(), rows.end(), [&criteria](const Challenge &left, const Challenge &right) {
        return before(left, right, criteria);
    });
    if (static_cast<int>(rows.size()) > criteria.top) rows.resize(static_cast<std::size_t>(criteria.top));
    return rows;
}

}  // namespace engine
