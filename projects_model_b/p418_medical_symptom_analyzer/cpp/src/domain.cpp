#include "common.hpp"

using namespace std;
using namespace engine;

int engine::riskIndex(int acuity, int weight) {
    return (acuity * weight) / 10;
}

string engine::riskBand(int risk) {
    if (risk >= 7000) return "CRITICAL";
    if (risk >= 4500) return "HIGH";
    if (risk >= 2000) return "MODERATE";
    return "LOW";
}

int engine::conditionRisk(const Condition& cond) {
    return riskIndex(cond.acuity, cond.weight);
}

string engine::conditionBand(const Condition& cond) {
    return riskBand(conditionRisk(cond));
}

Condition engine::copyCondition(const Condition& cond) {
    Condition copy;
    copy.cid = cond.cid;
    copy.name = cond.name;
    copy.acuity = cond.acuity;
    copy.weight = cond.weight;
    copy.symptoms = cond.symptoms;
    return copy;
}

const vector<string>& engine::sortOrders() {
    static const vector<string> orders = {
        "acuity_desc", "acuity_asc", "weight_desc", "id_asc",
    };
    return orders;
}
