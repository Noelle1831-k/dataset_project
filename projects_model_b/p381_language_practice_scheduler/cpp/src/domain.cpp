#include "common.hpp"
using namespace std;
using namespace engine;

const vector<string> &engine::skill_catalog() {
    static const vector<string> skills = {"vocab", "grammar", "listening",
                                          "speaking", "reading", "writing"};
    return skills;
}

Session engine::build_session(i64 sid, const string &lang, const string &skill,
                              i64 minutes, i64 difficulty) {
    bool known = false;
    for (const string &entry : skill_catalog()) {
        if (entry == skill) {
            known = true;
            break;
        }
    }
    if (!known) {
        throw EngineError(Status::BadArg, "BAD_SKILL");
    }
    if (minutes < MIN_PLAN || minutes > MAX_PLAN) {
        throw EngineError(Status::BadArg, "RANGE");
    }
    if (difficulty < 1 || difficulty > 5) {
        throw EngineError(Status::BadArg, "RANGE");
    }
    Session session;
    session.sid = sid;
    session.lang = lang;
    session.skill = skill;
    session.minutes = minutes;
    session.difficulty = difficulty;
    return session;
}

void engine::apply_log(Session &session, i64 minutes, i64 score) {
    if (minutes < 1 || minutes > MAX_PLAN) {
        throw EngineError(Status::BadArg, "RANGE");
    }
    if (score < 0 || score > SCORE_MAX) {
        throw EngineError(Status::BadArg, "RANGE");
    }
    session.actual += minutes;
    session.logs += 1;
    session.status = "completed";
    if (score > session.score) {
        session.score = score;
    }
}

i64 engine::pace_bps(const Session &session) {
    if (session.minutes <= 0) {
        return 0;
    }
    return (session.actual * 10000) / session.minutes;
}

bool engine::is_overrun(const Session &session) {
    return session.actual > session.minutes;
}

string engine::session_row(const Session &session) {
    return "ROW id=" + to_string(session.sid) + " lang=" + session.lang
        + " skill=" + session.skill + " minutes=" + to_string(session.minutes)
        + " difficulty=" + to_string(session.difficulty)
        + " score=" + to_string(session.score) + " status=" + session.status
        + " actual=" + to_string(session.actual);
}
