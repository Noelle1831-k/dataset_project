#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 total_strain(const Plan& plan) {
    i64 total = 0;
    for (const Session& session : plan.sessions) {
        total += session.strain;
    }
    return total;
}
}

const vector<string>& engine::sports() {
    static const vector<string> values = {"RUN", "SWIM", "CYCLE", "LIFT"};
    return values;
}

const vector<string>& engine::goals() {
    static const vector<string> values = {"ENDURANCE", "POWER", "RECOVERY"};
    return values;
}

const vector<string>& engine::metrics() {
    static const vector<string> values = {"VOLUME", "STRAIN", "SESSIONS"};
    return values;
}

bool engine::is_sport(const string& value) {
    const vector<string>& values = sports();
    return find(values.begin(), values.end(), value) != values.end();
}

bool engine::is_goal(const string& value) {
    const vector<string>& values = goals();
    return find(values.begin(), values.end(), value) != values.end();
}

bool engine::is_metric(const string& value) {
    const vector<string>& values = metrics();
    return find(values.begin(), values.end(), value) != values.end();
}

i64 Plan::capacity() const {
    return static_cast<i64>(weeks) * static_cast<i64>(weekly);
}

Plan engine::make_plan(const string& id, const string& sport,
                       const string& goal, int weeks, int weekly) {
    Plan plan;
    plan.id = id;
    plan.sport = sport;
    plan.goal = goal;
    plan.weeks = weeks;
    plan.weekly = weekly;
    return plan;
}

Session engine::make_session(int seq, int sets, int reps, int load, int rpe) {
    Session session;
    session.seq = seq;
    session.sets = sets;
    session.reps = reps;
    session.load = load;
    session.rpe = rpe;
    session.volume = static_cast<i64>(sets) * reps * load;
    session.strain = session.volume * rpe;
    return session;
}

string engine::status_for(const Plan& plan) {
    const int count = static_cast<int>(plan.sessions.size());
    if (count == 0) {
        return "BASE";
    }
    const i64 average = total_strain(plan) / count;
    if (average >= 3000) {
        return "PEAK";
    }
    if (average >= 1200) {
        return "BUILD";
    }
    return "RECOVERY";
}

string engine::tip_for(const Plan& plan) {
    const string status = status_for(plan);
    if (status == "PEAK") {
        return "DELOAD_AND_MOBILITY";
    }
    if (status == "BUILD") {
        return "PROGRESSIVE_OVERLOAD";
    }
    if (status == "RECOVERY") {
        return "TECHNIQUE_FIRST";
    }
    return "FOUNDATION_CONSISTENCY";
}
