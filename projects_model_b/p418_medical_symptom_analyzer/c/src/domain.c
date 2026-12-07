#include "common.h"

int dom_risk_index(int acuity, int weight) {
    return (acuity * weight) / 10;
}

const char *dom_risk_band(int risk) {
    if (risk >= 7000) return "CRITICAL";
    if (risk >= 4500) return "HIGH";
    if (risk >= 2000) return "MODERATE";
    return "LOW";
}

int dom_condition_risk(const Condition *cond) {
    return dom_risk_index(cond->acuity, cond->weight);
}

const char *dom_condition_band(const Condition *cond) {
    return dom_risk_band(dom_condition_risk(cond));
}

void dom_copy(Condition *dst, const Condition *src) {
    memcpy(dst, src, sizeof(Condition));
}

bool dom_has_symptom(const Condition *cond, const char *symptom) {
    int i;
    for (i = 0; i < cond->nsyms; i++) {
        if (strcmp(cond->syms[i], symptom) == 0) return true;
    }
    return false;
}
