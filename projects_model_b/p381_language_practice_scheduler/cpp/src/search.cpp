#include "common.hpp"
using namespace std;
using namespace engine;

namespace {

bool rank_less(const Session &left, const Session &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.sid < right.sid;
}

}  // namespace

FilterQuery engine::decode_filter(const vector<string> &tokens) {
    require_arity(tokens, 4);
    FilterQuery query;
    query.skill = tokens[1] == "any" ? "any" : decode_skill(tokens[1], skill_catalog());
    query.min_minutes = decode_int(tokens[2], 0, 100000);
    query.min_score = decode_int(tokens[3], 0, SCORE_MAX);
    return query;
}

vector<string> engine::apply_filter(const Registry &registry, const FilterQuery &query) {
    vector<Session> rows;
    for (const Session &session : registry.all()) {
        if (query.skill != "any" && session.skill != query.skill) {
            continue;
        }
        if (session.minutes < query.min_minutes) {
            continue;
        }
        if (session.score < query.min_score) {
            continue;
        }
        rows.push_back(session);
    }
    sort(rows.begin(), rows.end(), rank_less);
    vector<string> lines;
    lines.push_back("COUNT " + to_string(rows.size()));
    for (const Session &session : rows) {
        lines.push_back(session_row(session));
    }
    return lines;
}

vector<string> engine::build_leaderboard(const Registry &registry, i64 k) {
    vector<Session> items = registry.all();
    if (items.empty()) {
        throw EngineError(Status::Empty, "EMPTY");
    }
    sort(items.begin(), items.end(), rank_less);
    vector<string> lines;
    i64 limit = static_cast<i64>(items.size()) < k ? static_cast<i64>(items.size()) : k;
    for (i64 index = 0; index < limit; ++index) {
        const Session &session = items[static_cast<size_t>(index)];
        lines.push_back("RANK " + to_string(index + 1) + " id=" + to_string(session.sid)
            + " score=" + to_string(session.score) + " lang=" + session.lang);
    }
    return lines;
}
