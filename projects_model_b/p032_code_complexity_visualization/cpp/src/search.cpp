#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
void read_bound(const unordered_map<string, string>& pairs, const char* key,
                bool& present, i64& slot, i64 high) {
    if (pairs.count(string(key)) != 0) {
        present = true;
        slot = lex_parse_uint(pairs.at(string(key)), 0, high);
    }
}

i64 grade_rank(const std::string& grade) {
    if (grade == "CRITICAL") return 3;
    if (grade == "HIGH") return 2;
    if (grade == "MEDIUM") return 1;
    return 0;
}

bool less_value(const Snippet& left, const Snippet& right,
                const std::string& key) {
    if (key == "id") return left.ident < right.ident;
    if (key == "lang") return left.lang < right.lang;
    if (key == "grade") return grade_rank(left.grade) < grade_rank(right.grade);
    if (key == "risk") return left.risk < right.risk;
    if (key == "loc") return left.loc < right.loc;
    if (key == "cyclo") return left.cyclo < right.cyclo;
    if (key == "depth") return left.depth < right.depth;
    return left.dup < right.dup;
}

bool compare_snippet(const Snippet& left, const Snippet& right,
                     const std::string& key, const std::string& order) {
    bool descending = order == "desc";
    if (key == "id") {
        return descending ? left.ident > right.ident : left.ident < right.ident;
    }
    bool forward = less_value(left, right, key);
    bool backward = less_value(right, left, key);
    if (!forward && !backward) return left.ident < right.ident;
    return descending ? backward : forward;
}

bool matches_filter(const Snippet& snippet, const FilterSpec& spec) {
    if (spec.has_lang && snippet.lang != spec.lang) return false;
    if (spec.has_grade && snippet.grade != spec.grade) return false;
    if (spec.has_risk_min && snippet.risk < spec.risk_min) return false;
    if (spec.has_risk_max && snippet.risk > spec.risk_max) return false;
    if (spec.has_cyclo_min && snippet.cyclo < spec.cyclo_min) return false;
    if (spec.has_cyclo_max && snippet.cyclo > spec.cyclo_max) return false;
    if (spec.has_depth_min && snippet.depth < spec.depth_min) return false;
    if (spec.has_depth_max && snippet.depth > spec.depth_max) return false;
    if (spec.has_dup_min && snippet.dup < spec.dup_min) return false;
    if (spec.has_dup_max && snippet.dup > spec.dup_max) return false;
    return true;
}

void check_range(bool has_low, i64 low, bool has_high, i64 high) {
    if (has_low && has_high && low > high) throw CliError(Status::BadArg);
}
}  // namespace

FilterSpec engine::srch_build_filter(
    const std::unordered_map<std::string, std::string>& pairs) {
    lex_ensure_keys(pairs, {"lang", "grade", "risk_min", "risk_max",
                            "cyclo_min", "cyclo_max", "depth_min", "depth_max",
                            "dup_min", "dup_max", "sort", "order", "limit"});
    FilterSpec spec;
    if (pairs.count("lang") != 0) {
        spec.has_lang = true;
        spec.lang = lex_parse_choice(pairs.at("lang"), {"c", "cpp", "js", "py"});
    }
    if (pairs.count("grade") != 0) {
        spec.has_grade = true;
        spec.grade = pairs.at("grade");
        for (char& ch : spec.grade) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (spec.grade != "LOW" && spec.grade != "MEDIUM" &&
            spec.grade != "HIGH" && spec.grade != "CRITICAL") {
            throw CliError(Status::BadArg);
        }
    }
    read_bound(pairs, "risk_min", spec.has_risk_min, spec.risk_min, 10000);
    read_bound(pairs, "risk_max", spec.has_risk_max, spec.risk_max, 10000);
    read_bound(pairs, "cyclo_min", spec.has_cyclo_min, spec.cyclo_min, 10000);
    read_bound(pairs, "cyclo_max", spec.has_cyclo_max, spec.cyclo_max, 10000);
    read_bound(pairs, "depth_min", spec.has_depth_min, spec.depth_min, 1000);
    read_bound(pairs, "depth_max", spec.has_depth_max, spec.depth_max, 1000);
    read_bound(pairs, "dup_min", spec.has_dup_min, spec.dup_min, 1000);
    read_bound(pairs, "dup_max", spec.has_dup_max, spec.dup_max, 1000);
    check_range(spec.has_risk_min, spec.risk_min, spec.has_risk_max, spec.risk_max);
    check_range(spec.has_cyclo_min, spec.cyclo_min, spec.has_cyclo_max, spec.cyclo_max);
    check_range(spec.has_depth_min, spec.depth_min, spec.has_depth_max, spec.depth_max);
    check_range(spec.has_dup_min, spec.dup_min, spec.has_dup_max, spec.dup_max);
    spec.sort_key = lex_parse_choice(pairs.count("sort") ? pairs.at("sort") : "id",
                                     {"id", "risk", "grade", "loc", "cyclo",
                                      "depth", "dup"});
    spec.order = lex_parse_choice(pairs.count("order") ? pairs.at("order") : "asc",
                                  {"asc", "desc"});
    spec.limit = lex_parse_uint(pairs.count("limit") ? pairs.at("limit") : "0", 0, 1000);
    return spec;
}

LeaderSpec engine::srch_build_leader(
    const std::unordered_map<std::string, std::string>& pairs) {
    lex_ensure_keys(pairs, {"metric", "top", "order"});
    LeaderSpec spec;
    spec.metric = lex_parse_choice(pairs.count("metric") ? pairs.at("metric") : "risk",
                                   {"risk", "loc", "cyclo", "depth", "dup"});
    spec.top = lex_parse_uint(pairs.count("top") ? pairs.at("top") : "3", 1, 100);
    spec.order = lex_parse_choice(pairs.count("order") ? pairs.at("order") : "desc",
                                  {"asc", "desc"});
    return spec;
}

std::vector<Snippet> engine::srch_filter(const std::vector<Snippet>& items,
                                         const FilterSpec& spec) {
    vector<Snippet> chosen;
    for (const Snippet& snippet : items) {
        if (matches_filter(snippet, spec)) chosen.push_back(snippet);
    }
    sort(chosen.begin(), chosen.end(), [&](const Snippet& left, const Snippet& right) {
        return compare_snippet(left, right, spec.sort_key, spec.order);
    });
    if (spec.limit > 0 && static_cast<i64>(chosen.size()) > spec.limit) {
        chosen.resize(static_cast<size_t>(spec.limit));
    }
    return chosen;
}

std::vector<Snippet> engine::srch_rank(const std::vector<Snippet>& items,
                                       const LeaderSpec& spec) {
    vector<Snippet> ordered = items;
    sort(ordered.begin(), ordered.end(), [&](const Snippet& left, const Snippet& right) {
        return compare_snippet(left, right, spec.metric, spec.order);
    });
    if (static_cast<i64>(ordered.size()) > spec.top) {
        ordered.resize(static_cast<size_t>(spec.top));
    }
    return ordered;
}
