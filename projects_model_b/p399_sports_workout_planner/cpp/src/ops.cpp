#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const i64 ALERT_STRAIN = 6000;
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::create(const string& id, const string& sport,
                                       const string& goal, int weeks,
                                       int weekly) {
    if (registry_.get(id) != nullptr) {
        return {"ERR DUP_ID"};
    }
    Plan plan = make_plan(id, sport, goal, weeks, weekly);
    if (!journal_.record("PLAN", id)) {
        return {"ERR JOURNAL_FULL"};
    }
    registry_.add(plan);
    return {"OK PLAN id=" + id + " sport=" + sport + " goal=" + goal +
            " weeks=" + to_string(weeks) + " weekly=" + to_string(weekly) +
            " capacity=" + to_string(plan.capacity())};
}

vector<string> OperationEngine::log(const string& id, int sets, int reps,
                                    int load, int rpe) {
    Plan* plan = registry_.get(id);
    if (plan == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (static_cast<i64>(plan->sessions.size()) >= plan->capacity()) {
        return {"ERR CAPACITY"};
    }
    if (!journal_.record("LOG", id)) {
        return {"ERR JOURNAL_FULL"};
    }
    const int seq = static_cast<int>(plan->sessions.size()) + 1;
    const Session session = make_session(seq, sets, reps, load, rpe);
    plan->sessions.push_back(session);
    i64 total = 0;
    for (const Session& item : plan->sessions) {
        total += item.strain;
    }
    vector<string> lines = {
        "OK LOG id=" + id + " seq=" + to_string(session.seq) +
        " volume=" + to_string(session.volume) +
        " strain=" + to_string(session.strain) +
        " total=" + to_string(total),
    };
    if (session.strain >= ALERT_STRAIN) {
        lines.push_back("ALERT HIGH_STRAIN id=" + id +
                        " strain=" + to_string(session.strain));
    }
    return lines;
}

vector<string> OperationEngine::adjust(const string& id, int weekly,
                                       const string& goal) {
    Plan* plan = registry_.get(id);
    if (plan == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    const i64 new_capacity = static_cast<i64>(plan->weeks) * weekly;
    if (new_capacity < static_cast<i64>(plan->sessions.size())) {
        return {"ERR CAPACITY"};
    }
    if (!journal_.record("ADJUST", id, plan->weekly, plan->goal)) {
        return {"ERR JOURNAL_FULL"};
    }
    plan->weekly = weekly;
    plan->goal = goal;
    return {"OK ADJUST id=" + id + " weekly=" + to_string(weekly) +
            " goal=" + goal + " capacity=" + to_string(new_capacity)};
}
