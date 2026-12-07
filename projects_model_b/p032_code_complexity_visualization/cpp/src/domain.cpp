#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::dom_valid_id(const std::string& ident) {
    if (ident.empty() || ident.size() > 32) return false;
    for (char raw : ident) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

i64 engine::dom_compute_risk(i64 loc, i64 cyclo, i64 depth, i64 dup) {
    i64 dup_rate = (dup * 10000) / loc;
    i64 score = 100;
    score += min<i64>(5000, (cyclo - 1) * 320);
    score += min<i64>(2500, depth * 360);
    score += min<i64>(1500, (dup_rate * 1500) / 10000);
    score += min<i64>(1000, (loc / 10) * 40);
    return min<i64>(10000, score);
}

std::string engine::dom_grade_for(i64 risk) {
    if (risk >= 7500) return "CRITICAL";
    if (risk >= 5500) return "HIGH";
    if (risk >= 3000) return "MEDIUM";
    return "LOW";
}

Snippet engine::dom_build(const std::string& ident, const std::string& lang,
                          i64 loc, i64 cyclo, i64 depth, i64 dup, i64 seq) {
    Snippet snippet;
    snippet.ident = ident;
    snippet.lang = lang;
    snippet.loc = loc;
    snippet.cyclo = cyclo;
    snippet.depth = depth;
    snippet.dup = dup;
    snippet.seq = seq;
    snippet.risk = dom_compute_risk(loc, cyclo, depth, dup);
    snippet.grade = dom_grade_for(snippet.risk);
    return snippet;
}

Snippet engine::dom_revised(const Snippet& current, const MetricUpdate& changes) {
    i64 loc = changes.has_loc ? changes.loc : current.loc;
    i64 cyclo = changes.has_cyclo ? changes.cyclo : current.cyclo;
    i64 depth = changes.has_depth ? changes.depth : current.depth;
    i64 dup = changes.has_dup ? changes.dup : current.dup;
    return dom_build(current.ident, current.lang, loc, cyclo, depth, dup, current.seq);
}
