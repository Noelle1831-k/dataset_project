#include "common.h"

static const char *CATEGORIES[] = {
    "AUTH", "NETWORK", "DATA", "MALWARE", "PRIVILEGE"};
static const char *STATUSES[] = {
    "OPEN", "TRIAGED", "RESOLVED", "SUPPRESSED"};

long long dom_score(long long severity, long long confidence) {
    return severity * 1000 + confidence / 20;
}

long long dom_alert(long long severity, long long confidence) {
    return (severity >= 4 && confidence >= 8000) ? 1 : 0;
}

bool dom_valid_category(const char *category) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(category, CATEGORIES[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_status(const char *status) {
    for (int i = 0; i < 4; i++) {
        if (strcmp(status, STATUSES[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_transition(const char *old_status, const char *new_status) {
    if (strcmp(old_status, "OPEN") == 0) {
        return strcmp(new_status, "OPEN") == 0 ||
               strcmp(new_status, "TRIAGED") == 0 ||
               strcmp(new_status, "SUPPRESSED") == 0;
    }
    if (strcmp(old_status, "TRIAGED") == 0) {
        return strcmp(new_status, "TRIAGED") == 0 ||
               strcmp(new_status, "RESOLVED") == 0 ||
               strcmp(new_status, "SUPPRESSED") == 0;
    }
    if (strcmp(old_status, "RESOLVED") == 0) {
        return strcmp(new_status, "RESOLVED") == 0;
    }
    return strcmp(old_status, "SUPPRESSED") == 0 &&
           strcmp(new_status, "SUPPRESSED") == 0;
}

Finding dom_build(const char *id, const char *asset, const char *category,
                  long long severity, long long confidence) {
    Finding finding;
    memset(&finding, 0, sizeof(finding));
    snprintf(finding.id, sizeof(finding.id), "%s", id);
    snprintf(finding.asset, sizeof(finding.asset), "%s", asset);
    snprintf(finding.category, sizeof(finding.category), "%s", category);
    snprintf(finding.status, sizeof(finding.status), "OPEN");
    finding.severity = severity;
    finding.confidence = confidence;
    finding.score = dom_score(severity, confidence);
    finding.alert = dom_alert(severity, confidence);
    return finding;
}
