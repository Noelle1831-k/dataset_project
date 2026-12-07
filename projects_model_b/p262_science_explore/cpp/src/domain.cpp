#include "common.hpp"

namespace engine {

const std::vector<std::string>& DomainRules::domains() {
    static const std::vector<std::string> values = {"physics", "chemistry", "biology"};
    return values;
}

const std::vector<std::string>& DomainRules::instruments() {
    static const std::vector<std::string> values = {
        "microscope", "calorimeter", "telescope", "reactor", "sequencer"};
    return values;
}

bool DomainRules::isDomain(const std::string& value) {
    const std::vector<std::string>& values = domains();
    return std::find(values.begin(), values.end(), value) != values.end();
}

bool DomainRules::isInstrument(const std::string& value) {
    const std::vector<std::string>& values = instruments();
    return std::find(values.begin(), values.end(), value) != values.end();
}

bool DomainRules::allows(const std::string& domain, const std::string& instrument) {
    static const std::map<std::string, std::vector<std::string>> policy = {
        {"physics", {"telescope", "calorimeter"}},
        {"chemistry", {"calorimeter", "reactor"}},
        {"biology", {"microscope", "sequencer"}},
    };
    auto row = policy.find(domain);
    if (row == policy.end()) {
        return false;
    }
    const std::vector<std::string>& allowed = row->second;
    return std::find(allowed.begin(), allowed.end(), instrument) != allowed.end();
}

Session DomainRules::buildSession(const std::string& sid, const std::string& domain,
                                  const std::string& instrument, i64 calibration) {
    if (!isDomain(domain)) {
        throw CommandError{"BAD_DOMAIN"};
    }
    if (!isInstrument(instrument)) {
        throw CommandError{"BAD_INSTRUMENT"};
    }
    if (!allows(domain, instrument)) {
        throw CommandError{"POLICY_INSTRUMENT"};
    }
    if (calibration < 0 || calibration > kCalibrationHigh) {
        throw CommandError{"RANGE"};
    }
    Session session;
    session.sid = sid;
    session.domain = domain;
    session.instrument = instrument;
    session.calibration = calibration;
    return session;
}

void DomainRules::checkTrial(i64 value, std::size_t count) {
    if (value < kTrialLow || value > kTrialHigh) {
        throw CommandError{"RANGE"};
    }
    if (count >= kMaxTrials) {
        throw CommandError{"CAPACITY"};
    }
}

i64 DomainRules::medianOf(const Session& session) {
    if (session.trials.empty()) {
        return 0;
    }
    std::vector<i64> ordered = session.trials;
    std::sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 DomainRules::spreadOf(const Session& session) {
    if (session.trials.size() < 2) {
        return 0;
    }
    std::vector<i64> ordered = session.trials;
    std::sort(ordered.begin(), ordered.end());
    return ordered.back() - ordered.front();
}

i64 DomainRules::outliersOf(const Session& session) {
    if (session.trials.empty()) {
        return 0;
    }
    const i64 middle = medianOf(session);
    const i64 window = spreadOf(session);
    i64 total = 0;
    for (i64 value : session.trials) {
        i64 delta = value - middle;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta * 2 > window && delta > 40) {
            total += 1;
        }
    }
    return total;
}

i64 DomainRules::densityBonus(std::size_t trialCount) {
    return trialCount >= kMaxTrials ? 1600 : 0;
}

std::string DomainRules::classOf(const Session& session, i64 score) {
    if (session.trials.empty()) {
        return "sparse";
    }
    if (score >= kEliteThreshold) {
        return "elite";
    }
    return "nominal";
}

}  // namespace engine
