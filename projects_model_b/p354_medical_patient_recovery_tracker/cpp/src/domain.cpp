#include "common.hpp"

using namespace std;
using namespace engine;

const char *const engine::kStatusActive = "active";
const char *const engine::kStatusHold = "on_hold";
const char *const engine::kStatusDischarged = "discharged";
const char *const engine::kKindMed = "med";
const char *const engine::kKindPt = "pt";
const char *const engine::kKindAppt = "appt";

const std::vector<std::string> &engine::dom_plans() {
    static const vector<string> plans = {"basic", "plus", "intensive"};
    return plans;
}

const std::vector<std::string> &engine::dom_kinds() {
    static const vector<string> kinds = {"med", "pt", "appt"};
    return kinds;
}

const std::vector<std::string> &engine::dom_statuses() {
    static const vector<string> statuses = {"active", "on_hold", "discharged"};
    return statuses;
}

i64 engine::dom_weight(const std::string &kind) {
    if (kind == kKindPt) {
        return 120;
    }
    if (kind == kKindAppt) {
        return 105;
    }
    return 100;
}

Milestone::Milestone(int index, const std::string &label, i64 value)
    : seq(index), kind(label), points(value) {}

Milestone Milestone::clone() const {
    return Milestone(seq, kind, points);
}

Patient::Patient(const std::string &id, const std::string &label,
                 const std::string &tier, i64 base)
    : pid(id), name(label), plan(tier), baseline(base),
      status(engine::kStatusActive) {}

i64 Patient::weighted_total() const {
    i64 total = 0;
    for (size_t index = 0; index < milestones.size(); ++index) {
        total += milestones[index].points * dom_weight(milestones[index].kind);
    }
    return total;
}

i64 Patient::score() const {
    i64 value = baseline + weighted_total() / 100;
    return value > 1000 ? 1000 : value;
}

i64 Patient::adherence_bps() const {
    i64 target = 20000;
    if (plan == "basic") {
        target = 12000;
    } else if (plan == "intensive") {
        target = 32000;
    }
    i64 value = weighted_total() * 10000 / target;
    return value > 10000 ? 10000 : value;
}

std::string Patient::last_kind() const {
    return milestones.empty() ? "none" : milestones.back().kind;
}

std::string Patient::trend() const {
    if (milestones.empty()) {
        return "none";
    }
    if (milestones.size() == 1) {
        return milestones[0].points > 0 ? "rising" : "flat";
    }
    i64 last = milestones[milestones.size() - 1].points;
    i64 prior = milestones[milestones.size() - 2].points;
    if (last > prior) {
        return "rising";
    }
    return last == prior ? "flat" : "falling";
}

Patient Patient::clone() const {
    Patient copy(pid, name, plan, baseline);
    copy.status = status;
    for (size_t index = 0; index < milestones.size(); ++index) {
        copy.milestones.push_back(milestones[index].clone());
    }
    return copy;
}

bool engine::dom_valid_name(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        unsigned char ch = static_cast<unsigned char>(text[index]);
        bool allowed = (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z')
            || (ch >= 'a' && ch <= 'z') || ch == '-' || ch == '_';
        if (!allowed) {
            return false;
        }
    }
    return true;
}

Patient engine::dom_build_patient(const std::string &pid, const std::string &name,
                                  const std::string &plan, i64 baseline) {
    if (pid.size() > 16 || !dom_valid_name(pid)) {
        throw EngineError(Status::BadArg);
    }
    if (!dom_valid_name(name)) {
        throw EngineError(Status::BadArg);
    }
    if (find(dom_plans().begin(), dom_plans().end(), plan) == dom_plans().end()) {
        throw EngineError(Status::BadArg);
    }
    if (baseline < 0 || baseline > 800) {
        throw EngineError(Status::Range);
    }
    return Patient(pid, name, plan, baseline);
}

Milestone engine::dom_add_milestone(Patient &patient, const std::string &kind, i64 points) {
    if (patient.status == kStatusDischarged) {
        throw EngineError(Status::Locked);
    }
    if (find(dom_kinds().begin(), dom_kinds().end(), kind) == dom_kinds().end()) {
        throw EngineError(Status::BadArg);
    }
    if (points < 0 || points > 200) {
        throw EngineError(Status::BadArg);
    }
    Milestone item(static_cast<int>(patient.milestones.size()) + 1, kind, points);
    patient.milestones.push_back(item);
    return item;
}

void engine::dom_change_status(Patient &patient, const std::string &status) {
    if (patient.status == kStatusDischarged) {
        throw EngineError(Status::Locked);
    }
    if (find(dom_statuses().begin(), dom_statuses().end(), status) == dom_statuses().end()) {
        throw EngineError(Status::BadArg);
    }
    if (status == patient.status) {
        throw EngineError(Status::BadArg);
    }
    patient.status = status;
}
