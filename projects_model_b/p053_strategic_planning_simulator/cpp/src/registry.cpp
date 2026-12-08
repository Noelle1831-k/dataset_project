#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Plan& plan) {
    plans[plan.pid] = plan;
}

Plan* Registry::get(const string& pid) {
    auto found = plans.find(pid);
    return found == plans.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& pid) const {
    return plans.find(pid) != plans.end();
}

size_t Registry::size() const {
    return plans.size();
}

vector<Plan*> Registry::ordered() {
    vector<string> ids;
    ids.reserve(plans.size());
    for (const auto& item : plans) {
        ids.push_back(item.first);
    }
    sort(ids.begin(), ids.end());
    vector<Plan*> result;
    for (const string& pid : ids) {
        result.push_back(&plans.at(pid));
    }
    return result;
}

size_t Registry::completed_count() const {
    size_t count = 0;
    for (const auto& item : plans) {
        if (domain::plan_status(item.second) == "complete") {
            ++count;
        }
    }
    return count;
}

i64 Registry::total_spent() const {
    i64 total = 0;
    for (const auto& item : plans) {
        total += item.second.spent;
    }
    return total;
}
