#include "common.hpp"

using namespace std;
using namespace engine;

static i64 numeric_field(const Skill& value, const string& field) {
    if (field == "score") {
        return score_of(value);
    }
    if (field == "attr") {
        return value.attr;
    }
    if (field == "complexity") {
        return value.complexity;
    }
    return value.progression;
}

vector<string> engine::evaluate_query(
    const SkillRegistry& registry, const map<string, string>& values) {
    if (!has_only_keys(values, {"mode", "min_attr", "max_complexity",
                                "min_progression", "sort", "order", "limit"})) {
        return {"ERR ARG"};
    }
    string mode = values.count("mode") ? values.at("mode") : "all";
    string sort = values.count("sort") ? values.at("sort") : "score";
    string order = values.count("order") ? values.at("order") : "desc";
    for (char& ch : mode) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (char& ch : sort) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    for (char& ch : order) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if ((mode != "all" && mode != "ready" && mode != "training" &&
         mode != "blocked") ||
        (sort != "id" && sort != "score" && sort != "attr" &&
         sort != "complexity" && sort != "progression") ||
        (order != "asc" && order != "desc")) {
        return {"ERR ARG"};
    }
    struct Limits {
        i64 min_attr = 0;
        i64 max_complexity = 10;
        i64 min_progression = 0;
        i64 limit = 100;
    } limits;
    struct Request {
        string key;
        i64 low;
        i64 high;
        i64* target;
    };
    const Request requests[] = {
        {"min_attr", 0, 100, &limits.min_attr},
        {"max_complexity", 1, 10, &limits.max_complexity},
        {"min_progression", 0, 100, &limits.min_progression},
        {"limit", 1, 100, &limits.limit},
    };
    for (const Request& request : requests) {
        auto found = values.find(request.key);
        if (found != values.end() &&
            !parse_int_strict(found->second, request.low, request.high,
                              *request.target)) {
            return {"ERR ARG"};
        }
    }
    vector<Skill> rows;
    for (const Skill& value : registry.all()) {
        string band = band_for(score_of(value));
        for (char& ch : band) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (mode != "all" && band != mode) {
            continue;
        }
        if (value.attr < limits.min_attr ||
            value.complexity > limits.max_complexity ||
            value.progression < limits.min_progression) {
            continue;
        }
        rows.push_back(value);
    }
    std::sort(rows.begin(), rows.end(), [](const Skill& left, const Skill& right) {
        return left.skill < right.skill;
    });
    std::stable_sort(rows.begin(), rows.end(),
        [&](const Skill& left, const Skill& right) {
            if (sort == "id") {
                return order == "asc" ? left.skill < right.skill
                                      : left.skill > right.skill;
            }
            const i64 lv = numeric_field(left, sort);
            const i64 rv = numeric_field(right, sort);
            return order == "asc" ? lv < rv : lv > rv;
        });
    if (rows.size() > static_cast<size_t>(limits.limit)) {
        rows.resize(static_cast<size_t>(limits.limit));
    }
    vector<string> output;
    output.push_back("RESULT count=" + to_string(rows.size()));
    for (const Skill& value : rows) {
        output.push_back(render_skill_row(value));
    }
    return output;
}

vector<string> engine::evaluate_leaderboard(
    const SkillRegistry& registry, const map<string, string>& values) {
    if (!has_only_keys(values, {"top"}) || values.count("top") == 0) {
        return {"ERR ARG"};
    }
    i64 top = 0;
    if (!parse_int_strict(values.at("top"), 1, 100, top)) {
        return {"ERR ARG"};
    }
    vector<Skill> rows = registry.all();
    std::sort(rows.begin(), rows.end(), [](const Skill& left, const Skill& right) {
        return left.skill < right.skill;
    });
    std::stable_sort(rows.begin(), rows.end(), [](const Skill& left, const Skill& right) {
        return score_of(left) > score_of(right);
    });
    if (rows.size() > static_cast<size_t>(top)) {
        rows.resize(static_cast<size_t>(top));
    }
    vector<string> output;
    i64 position = 1;
    for (const Skill& value : rows) {
        const i64 score = score_of(value);
        output.push_back("RANK " + to_string(position) + " " + value.skill +
                         " score=" + to_string(score) +
                         " status=" + band_for(score));
        position += 1;
    }
    return output;
}
