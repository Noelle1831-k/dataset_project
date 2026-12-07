#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add_exercise(const Exercise& item) {
    exercises_[item.ex_id] = item;
}

const Exercise* Registry::get_exercise(const string& ex_id) const {
    auto found = exercises_.find(ex_id);
    return found == exercises_.end() ? nullptr : &found->second;
}

void Registry::add_plan(const Enrollment& plan) {
    plans_[plan.patient] = plan;
}

const Enrollment* Registry::get_plan(const string& patient) const {
    auto found = plans_.find(patient);
    return found == plans_.end() ? nullptr : &found->second;
}

void Registry::add_session(const Session& session) {
    sessions_[session.patient].push_back(session);
    total_sessions_ += 1;
}

const vector<Session>& Registry::sessions_for(const string& patient) const {
    static const vector<Session> empty;
    auto found = sessions_.find(patient);
    return found == sessions_.end() ? empty : found->second;
}

vector<Exercise> Registry::all_exercises() const {
    vector<Exercise> rows;
    for (const auto& pair : exercises_) rows.push_back(pair.second);
    return rows;
}

vector<Enrollment> Registry::all_plans() const {
    vector<Enrollment> rows;
    for (const auto& pair : plans_) rows.push_back(pair.second);
    return rows;
}

RegistryState Registry::snapshot() const {
    RegistryState frame;
    frame.exercises = exercises_;
    frame.plans = plans_;
    frame.sessions = sessions_;
    frame.total_sessions = total_sessions_;
    return frame;
}

void Registry::restore(const RegistryState& frame) {
    exercises_ = frame.exercises;
    plans_ = frame.plans;
    sessions_ = frame.sessions;
    total_sessions_ = frame.total_sessions;
}
