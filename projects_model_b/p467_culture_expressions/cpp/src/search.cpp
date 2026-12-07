#include "common.hpp"
using namespace std;
using namespace engine;

static bool known_kind(const string& kind) {
    return kind == "art" || kind == "music" || kind == "dance" || kind == "story";
}

static bool rank_before(const Expression& left, const Expression& right) {
    if (left.score != right.score) return left.score > right.score;
    return left.id < right.id;
}

vector<string> engine::srch_filter(const Registry& registry, const Args& args) {
    if (lex_unknown(args, {"kind", "region", "status", "min_score", "max_score"})) return {"ERR ARG"};
    if (args.has("kind") && !known_kind(*args.get("kind"))) return {"ERR ARG"};
    string region;
    Status status = lex_text(args, "region", 16, false, "", region);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    string state;
    status = lex_text(args, "status", 8, false, "", state);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    if (args.has("status") && state != "active" && state != "archived") return {"ERR ARG"};
    i64 low = 0;
    i64 high = 10000;
    status = lex_int(args, "min_score", 0, 10000, false, 0, low);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    status = lex_int(args, "max_score", 0, 10000, false, 10000, high);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    if (low > high) return {"ERR RANGE"};
    vector<Expression> chosen;
    for (const Expression& expr : registry.ordered()) {
        if (args.has("kind") && expr.kind != *args.get("kind")) continue;
        if (args.has("region") && expr.region != region) continue;
        if (args.has("status") && dom_status(expr) != state) continue;
        if (expr.score < low || expr.score > high) continue;
        chosen.push_back(expr);
    }
    sort(chosen.begin(), chosen.end(), rank_before);
    vector<string> lines = {"FILTER COUNT=" + to_string(chosen.size())};
    for (const Expression& expr : chosen) lines.push_back(dom_line(expr));
    return lines;
}

vector<string> engine::srch_leaderboard(const Registry& registry, const Args& args) {
    if (lex_unknown(args, {"k", "kind", "region"})) return {"ERR ARG"};
    if (args.has("kind") && !known_kind(*args.get("kind"))) return {"ERR ARG"};
    i64 k = 5;
    Status status = lex_int(args, "k", 1, 100, false, 5, k);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    string region;
    status = lex_text(args, "region", 16, false, "", region);
    if (status != Status::Ok) return {"ERR " + lex_code(status)};
    vector<Expression> chosen;
    for (const Expression& expr : registry.ordered()) {
        if (expr.archived) continue;
        if (args.has("kind") && expr.kind != *args.get("kind")) continue;
        if (args.has("region") && expr.region != region) continue;
        chosen.push_back(expr);
    }
    sort(chosen.begin(), chosen.end(), rank_before);
    if (static_cast<i64>(chosen.size()) > k) chosen.resize(static_cast<size_t>(k));
    vector<string> lines = {"LEADERBOARD COUNT=" + to_string(chosen.size())};
    for (size_t i = 0; i < chosen.size(); ++i) {
        const Expression& expr = chosen[i];
        lines.push_back("RANK " + to_string(i + 1) + " id=" + expr.id + " score=" +
                        to_string(expr.score) + " kind=" + expr.kind + " region=" + expr.region);
    }
    return lines;
}
