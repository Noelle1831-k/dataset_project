#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> OperationEngine::register_session(const vector<string> &tokens) {
    require_arity(tokens, 6);
    i64 sid = decode_int(tokens[1], 1, MAX_ID);
    string lang = decode_ident(tokens[2]);
    string skill = decode_skill(tokens[3], skill_catalog());
    i64 minutes = decode_int(tokens[4], MIN_PLAN, MAX_PLAN);
    i64 difficulty = decode_int(tokens[5], 1, 5);
    Session session = build_session(sid, lang, skill, minutes, difficulty);
    registry.add(session);
    journal.record_register(session.sid);
    return {"OK id=" + to_string(session.sid) + " status=" + session.status};
}

vector<string> OperationEngine::log_practice(const vector<string> &tokens) {
    require_arity(tokens, 4);
    i64 sid = decode_int(tokens[1], 1, MAX_ID);
    i64 minutes = decode_int(tokens[2], 1, MAX_PLAN);
    i64 score = decode_int(tokens[3], 0, SCORE_MAX);
    Session &session = registry.require_mutable(sid);
    Session snapshot = session;
    journal.record_log(snapshot);
    apply_log(session, minutes, score);
    return {"OK id=" + to_string(session.sid) + " logs=" + to_string(session.logs)
        + " total=" + to_string(session.actual) + " score=" + to_string(session.score)
        + " pace=" + to_string(pace_bps(session))
        + " overrun=" + to_string(is_overrun(session) ? 1 : 0)};
}

vector<string> OperationEngine::remove_session(const vector<string> &tokens) {
    require_arity(tokens, 2);
    i64 sid = decode_int(tokens[1], 1, MAX_ID);
    const Session &session = registry.require_session(sid);
    journal.record_remove(session);
    registry.remove_session(sid);
    return {"OK removed=" + to_string(sid) + " remaining=" + to_string(registry.count())};
}
