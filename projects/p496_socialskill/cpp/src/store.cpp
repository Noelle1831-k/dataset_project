#include "app.hpp"

void init_state(State &st) {
    st.users.clear();
    st.exercises.clear();
    st.logs.clear();
}

User *find_user(State &st, const std::string &uid) {
    for (size_t i = 0; i < st.users.size(); i++) {
        if (st.users[i].uid == uid) {
            return &st.users[i];
        }
    }
    return NULL;
}

Exercise *find_exercise(State &st, const std::string &eid) {
    for (size_t i = 0; i < st.exercises.size(); i++) {
        if (st.exercises[i].eid == eid) {
            return &st.exercises[i];
        }
    }
    return NULL;
}

User &add_user(State &st, const std::string &uid, int level) {
    User user;
    user.uid = uid;
    user.level = level;
    user.attempts = 0;
    user.points = 0;
    user.score_sum = 0;
    user.best = 0;
    user.goal = 0;
    for (int i = 0; i < SKILL_COUNT; i++) {
        user.skills[i].attempts = 0;
        user.skills[i].points = 0;
        user.skills[i].score_sum = 0;
    }
    st.users.push_back(user);
    return st.users.back();
}

Exercise &add_exercise(State &st, const std::string &eid, int skill, int difficulty) {
    Exercise ex;
    ex.eid = eid;
    ex.skill = skill;
    ex.difficulty = difficulty;
    ex.base = difficulty * 10;
    st.exercises.push_back(ex);
    return st.exercises.back();
}

bool drop_last_user(State &st) {
    if (st.users.size() == 0) {
        return false;
    }
    st.users.pop_back();
    return true;
}

bool drop_last_exercise(State &st) {
    if (st.exercises.size() == 0) {
        return false;
    }
    st.exercises.pop_back();
    return true;
}

void append_log(State &st, const LogRecord &rec) {
    st.logs.push_back(rec);
}

bool drop_last_log(State &st, LogRecord &out) {
    if (st.logs.size() == 0) {
        return false;
    }
    out = st.logs.back();
    st.logs.pop_back();
    return true;
}

int recompute_best(const State &st, const std::string &uid) {
    int best = 0;
    for (size_t i = 0; i < st.logs.size(); i++) {
        const LogRecord &rec = st.logs[i];
        if (rec.uid == uid && rec.score > best) {
            best = rec.score;
        }
    }
    return best;
}

long long total_points(const State &st) {
    long long total = 0;
    for (size_t i = 0; i < st.users.size(); i++) {
        total += st.users[i].points;
    }
    return total;
}
