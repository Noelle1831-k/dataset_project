#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::register_learner(Registry &registry, Journal &journal,
                                        const string &learner_id,
                                        const string &name, i64 target) {
    if (registry.contains(learner_id)) {
        return {"ERR DUPLICATE"};
    }
    Learner learner;
    learner.learner_id = learner_id;
    learner.name = name;
    learner.target = target;
    registry.add(learner);
    journal.record("REGISTER", learner_id, nullptr);
    return {"OK REGISTER id=" + learner_id};
}

vector<string> engine::log_session(Registry &registry, Journal &journal,
                                   const string &learner_id, i64 minutes,
                                   i64 vocab, i64 grammar) {
    Learner *learner = registry.get(learner_id);
    if (learner == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (learner->status == "paused") {
        return {"ERR PAUSED"};
    }
    Learner before = *learner;
    learner->sessions += 1;
    learner->minutes += minutes;
    learner->vocab += vocab;
    learner->grammar += grammar;
    journal.record("LOG", learner_id, &before);
    string line = "OK LOG id=" + learner_id + " sessions="
        + to_string(learner->sessions) + " minutes=" + to_string(learner->minutes)
        + " vocab=" + to_string(learner->vocab) + " grammar="
        + to_string(learner->grammar);
    string alert = crossing_alert(before, *learner);
    if (!alert.empty()) {
        line += "\nALERT id=" + learner_id + " code=" + alert;
    }
    return {line};
}

vector<string> engine::update_learner(Registry &registry, Journal &journal,
                                      const string &learner_id,
                                      const string &field,
                                      const string &value) {
    Learner *learner = registry.get(learner_id);
    if (learner == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Learner before = *learner;
    if (field == "name") {
        if (!is_name(value)) {
            return {"ERR BAD_ARG"};
        }
        learner->name = value;
    } else if (field == "target") {
        i64 target = 0;
        if (!to_int(value, 1, 10000, target)) {
            return {"ERR BAD_ARG"};
        }
        learner->target = target;
    } else if (field == "status") {
        if (!valid_status(value)) {
            return {"ERR BAD_ARG"};
        }
        learner->status = value;
    } else {
        return {"ERR BAD_ARG"};
    }
    journal.record("UPDATE", learner_id, &before);
    return {"OK UPDATE id=" + learner_id + " field=" + field + " value=" + value};
}

vector<string> engine::remove_learner(Registry &registry, Journal &journal,
                                      const string &learner_id) {
    const Learner *learner = registry.get(learner_id);
    if (learner == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Learner before = *learner;
    registry.remove(learner_id);
    journal.record("REMOVE", learner_id, &before);
    return {"OK REMOVE id=" + learner_id};
}
