#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::commit(const std::string& action, const std::string& sid,
                             const std::vector<Session>& state) {
    journal_.record(action, sid, state);
}

std::vector<std::string> OperationEngine::registerSession(const std::string& sid,
                                                          const std::string& domain,
                                                          const std::string& instrument,
                                                          i64 calibration) {
    Session session = DomainRules::buildSession(sid, domain, instrument, calibration);
    if (registry_.find(sid) != nullptr) {
        throw CommandError{"DUPLICATE"};
    }
    commit("REGISTER", sid, registry_.snapshot());
    registry_.add(session);
    return {"OK REGISTER " + sid + " domain=" + domain + " instrument=" + instrument};
}

std::vector<std::string> OperationEngine::measure(const std::string& sid, i64 value) {
    Session* session = registry_.findMutable(sid);
    if (session == nullptr) {
        throw CommandError{"NOT_FOUND"};
    }
    DomainRules::checkTrial(value, session->trials.size());
    commit("MEASURE", sid, registry_.snapshot());
    session->trials.push_back(value);
    const i64 score = Metrics::scoreSession(*session);
    std::vector<std::string> lines = {
        "OK MEASURE " + sid + " n=" + std::to_string(session->trials.size()) +
            " median=" + std::to_string(DomainRules::medianOf(*session)),
    };
    if (score >= kAlertThreshold) {
        lines.push_back("ALERT " + sid + " score=" + std::to_string(score) +
                        " class=" + DomainRules::classOf(*session, score));
    }
    return lines;
}

std::vector<std::string> OperationEngine::amend(const std::string& sid, i64 index,
                                                i64 value) {
    Session* session = registry_.findMutable(sid);
    if (session == nullptr) {
        throw CommandError{"NOT_FOUND"};
    }
    if (index < 1 || index > static_cast<i64>(session->trials.size())) {
        throw CommandError{"RANGE"};
    }
    if (value < kTrialLow || value > kTrialHigh) {
        throw CommandError{"RANGE"};
    }
    const std::size_t slot = static_cast<std::size_t>(index - 1);
    commit("AMEND", sid, registry_.snapshot());
    session->trials[slot] = value;
    const i64 score = Metrics::scoreSession(*session);
    std::vector<std::string> lines = {
        "OK AMEND " + sid + " idx=" + std::to_string(index) +
            " value=" + std::to_string(value) +
            " median=" + std::to_string(DomainRules::medianOf(*session)),
    };
    if (score >= kAlertThreshold) {
        lines.push_back("ALERT " + sid + " score=" + std::to_string(score) +
                        " class=" + DomainRules::classOf(*session, score));
    }
    return lines;
}

std::vector<std::string> OperationEngine::discard(const std::string& sid) {
    if (registry_.find(sid) == nullptr) {
        throw CommandError{"NOT_FOUND"};
    }
    commit("DISCARD", sid, registry_.snapshot());
    registry_.remove(sid);
    return {"OK DISCARD " + sid + " count=" + std::to_string(registry_.sessionCount())};
}

std::vector<std::string> OperationEngine::rollback(i64 steps) {
    if (steps < 1) {
        throw CommandError{"RANGE"};
    }
    RollbackOutcome outcome = journal_.rollback(static_cast<std::size_t>(steps));
    if (outcome.applied == 0) {
        throw CommandError{"EMPTY"};
    }
    registry_.restore(outcome.state);
    return {"OK ROLLBACK applied=" + std::to_string(outcome.applied) +
            " depth=" + std::to_string(journal_.depth())};
}

}  // namespace engine
