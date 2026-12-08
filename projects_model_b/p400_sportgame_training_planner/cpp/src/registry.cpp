#include "common.hpp"

namespace engine {
using namespace std;

void reg_add_athlete(Registry &registry, const Athlete &athlete) {
    registry.athletes.emplace(athlete.id, athlete);
}

Athlete *reg_find_athlete(Registry &registry, const string &id) {
    auto found = registry.athletes.find(id);
    return found == registry.athletes.end() ? nullptr : &found->second;
}

Plan *reg_find_plan(Registry &registry, const string &id) {
    auto found = registry.plans.find(id);
    return found == registry.plans.end() ? nullptr : &found->second;
}

string reg_issue_plan_id(Registry &registry) {
    if (registry.plans.size() >= 512u) {
        return "";
    }
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "P%04d", registry.nextPlan);
    registry.nextPlan += 1;
    return string(buffer);
}

void reg_add_plan(Registry &registry, const Plan &plan) {
    registry.plans.emplace(plan.id, plan);
}

int reg_pending_count(const Registry &registry, const string &athleteId) {
    int count = 0;
    for (const auto &entry : registry.plans) {
        const Plan &plan = entry.second;
        if (plan.athleteId == athleteId && plan.status == "PENDING") {
            count += 1;
        }
    }
    return count;
}

vector<Plan> reg_completed_plans(const Registry &registry,
                                 const string &athleteId) {
    vector<Plan> rows;
    for (const auto &entry : registry.plans) {
        if (entry.second.athleteId == athleteId
            && entry.second.status == "COMPLETED") {
            rows.push_back(entry.second);
        }
    }
    return rows;
}

vector<Athlete> reg_all_athletes(const Registry &registry) {
    vector<Athlete> rows;
    for (const auto &entry : registry.athletes) {
        rows.push_back(entry.second);
    }
    return rows;
}
}
