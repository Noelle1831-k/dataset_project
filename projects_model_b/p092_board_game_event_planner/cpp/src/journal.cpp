#include "common.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

void JournalLog::recordPlan(const string &eventId, const Plan &plan) {
    stacks_[eventId].push_back(plan);
}

void JournalLog::dropPlan(const string &eventId, i64 seq) {
    auto stack = stacks_.find(eventId);
    if (stack == stacks_.end()) {
        return;
    }
    auto &plans = stack->second;
    auto removed = remove_if(plans.begin(), plans.end(),
                             [seq](const Plan &plan) { return plan.seq == seq; });
    plans.erase(removed, plans.end());
}

bool JournalLog::undoPlan(const string &eventId, Plan &result) {
    auto stack = stacks_.find(eventId);
    if (stack == stacks_.end() || stack->second.empty()) {
        return false;
    }
    result = stack->second.back();
    stack->second.pop_back();
    return true;
}

size_t JournalLog::depth(const string &eventId) const {
    auto stack = stacks_.find(eventId);
    return stack == stacks_.end() ? 0 : stack->second.size();
}
