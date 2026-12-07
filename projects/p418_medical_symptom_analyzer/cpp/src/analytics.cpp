#include "app.hpp"
#include <set>

std::string top_match_condition(const std::vector<CaseRecord> &cases) {
    std::map<std::string, int> counts;
    for (std::size_t index = 0; index < cases.size(); index += 1) {
        for (std::size_t match = 0; match < cases[index].matches.size(); match += 1) {
            counts[cases[index].matches[match].cond_id] += 1;
        }
    }
    std::string best_id = "-";
    int best_count = 0;
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        if (it->second > best_count) {
            best_id = it->first;
            best_count = it->second;
        }
    }
    return best_id;
}

std::string global_stats(const Store &store) {
    int total_severity = 0;
    int total_cost = 0;
    std::set<std::string> symptoms;
    for (std::map<std::string, Condition>::const_iterator it = store.conditions.begin();
         it != store.conditions.end(); ++it) {
        total_severity += it->second.severity;
        total_cost += it->second.cost;
        for (std::size_t index = 0; index < it->second.symptoms.size(); index += 1) {
            symptoms.insert(it->second.symptoms[index]);
        }
    }
    int count = static_cast<int>(store.conditions.size());
    int avg_severity = count == 0 ? 0 : total_severity / count;
    int avg_cost = count == 0 ? 0 : total_cost / count;
    std::string top_id = top_match_condition(store.cases);
    return "STATS conditions=" + std::to_string(count) + " symptoms=" +
           std::to_string(symptoms.size()) + " cases=" +
           std::to_string(store.cases.size()) + " avg_severity=" +
           std::to_string(avg_severity) + " avg_cost=" + std::to_string(avg_cost) +
           " top_condition=" + top_id;
}

std::string patient_stats(const Store &store, const std::string &patient) {
    std::vector<CaseRecord> cases;
    std::set<std::string> symptoms;
    int total_match = 0;
    int match_count = 0;
    for (std::size_t index = 0; index < store.cases.size(); index += 1) {
        const CaseRecord &item = store.cases[index];
        if (item.patient != patient) {
            continue;
        }
        cases.push_back(item);
        for (std::size_t symptom = 0; symptom < item.symptoms.size(); symptom += 1) {
            symptoms.insert(item.symptoms[symptom]);
        }
        for (std::size_t match = 0; match < item.matches.size(); match += 1) {
            total_match += item.matches[match].score;
            match_count += 1;
        }
    }
    int avg_match = match_count == 0 ? 0 : total_match / match_count;
    std::string top_id = top_match_condition(cases);
    return "PSTATS " + patient + " cases=" + std::to_string(cases.size()) +
           " symptoms=" + std::to_string(symptoms.size()) + " avg_match=" +
           std::to_string(avg_match) + " top_condition=" + top_id;
}
