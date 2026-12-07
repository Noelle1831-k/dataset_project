#include "app.hpp"

Condition::Condition() : severity(0), cost(0) {}

Condition::Condition(const std::string &id, const std::string &label, int sev,
                     int cents, const std::vector<std::string> &syms)
    : cond_id(id), name(label), severity(sev), cost(cents), symptoms(syms) {}

Condition Condition::clone() const {
    return Condition(cond_id, name, severity, cost, symptoms);
}

std::string Condition::csv() const {
    std::string result;
    for (std::size_t index = 0; index < symptoms.size(); index += 1) {
        if (index > 0) {
            result += ",";
        }
        result += symptoms[index];
    }
    return result;
}

CaseMatch::CaseMatch(const std::string &id, int value) : cond_id(id), score(value) {}

CaseRecord::CaseRecord(const std::string &id, const std::string &who,
                       const std::vector<std::string> &syms,
                       const std::vector<CaseMatch> &found)
    : case_id(id), patient(who), symptoms(syms), matches(found) {}

Action::Action() : seq(0), has_before(false) {}

Store::Store() : case_counter(0) {}

bool Store::has_condition(const std::string &cond_id) const {
    return conditions.find(cond_id) != conditions.end();
}

const Condition *Store::get_condition(const std::string &cond_id) const {
    std::map<std::string, Condition>::const_iterator found = conditions.find(cond_id);
    if (found == conditions.end()) {
        return nullptr;
    }
    return &found->second;
}

void Store::put_condition(const Condition &condition) {
    conditions[condition.cond_id] = condition;
}

bool Store::delete_condition(const std::string &cond_id) {
    std::map<std::string, Condition>::iterator found = conditions.find(cond_id);
    if (found == conditions.end()) {
        return false;
    }
    conditions.erase(found);
    return true;
}

std::string Store::next_case_id() {
    case_counter += 1;
    char buffer[24];
    std::snprintf(buffer, sizeof(buffer), "C%04d", case_counter);
    return std::string(buffer);
}

void Store::add_case(const CaseRecord &item) {
    cases.push_back(item);
}

bool Store::remove_case(const std::string &case_id) {
    for (std::size_t index = 0; index < cases.size(); index += 1) {
        if (cases[index].case_id == case_id) {
            cases.erase(cases.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}
