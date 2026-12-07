#include "common.h"

static bool one_of(const char *value, const char *const *choices, size_t count) {
    for (size_t index = 0; index < count; index++) if (strcmp(value, choices[index]) == 0) return true;
    return false;
}

static const char *field_at(char **keys, char **values, int count, const char *key) {
    for (int index = 0; index < count; index++) if (strcmp(keys[index], key) == 0) return values[index];
    return NULL;
}

int64_t dom_risk(const DomThreat *threat) { return threat->severity * 100 + threat->confidence; }

StatusCode dom_make(DomThreat *threat, char **keys, char **values, int count) {
    static const char *const sources[] = {"net", "log", "user", "host"};
    static const char *const categories[] = {"malware", "phish", "intrusion", "anomaly", "exfil"};
    static const char *const statuses[] = {"open", "triage", "closed"};
    const char *id = field_at(keys, values, count, "id");
    const char *severity = field_at(keys, values, count, "severity");
    const char *confidence = field_at(keys, values, count, "confidence");
    const char *source = field_at(keys, values, count, "source");
    const char *category = field_at(keys, values, count, "category");
    if (id == NULL || severity == NULL || confidence == NULL || source == NULL || category == NULL) return ST_BAD_ARG;
    memset(threat, 0, sizeof(*threat));
    if (lex_parse_id(id) != ST_OK || lex_parse_i64(severity, 1, 10, &threat->severity) != ST_OK ||
        lex_parse_i64(confidence, 0, 100, &threat->confidence) != ST_OK) return ST_BAD_VALUE;
    if (!one_of(source, sources, 4) || !one_of(category, categories, 5)) return ST_BAD_VALUE;
    const char *status = field_at(keys, values, count, "status");
    if (status == NULL) status = "open";
    if (!one_of(status, statuses, 3)) return ST_BAD_VALUE;
    strncpy(threat->id, id, sizeof(threat->id) - 1);
    strncpy(threat->source, source, sizeof(threat->source) - 1);
    strncpy(threat->category, category, sizeof(threat->category) - 1);
    strncpy(threat->status, status, sizeof(threat->status) - 1);
    return ST_OK;
}

StatusCode dom_apply(DomThreat *threat, const char *key, const char *value) {
    static const char *const sources[] = {"net", "log", "user", "host"};
    static const char *const categories[] = {"malware", "phish", "intrusion", "anomaly", "exfil"};
    static const char *const statuses[] = {"open", "triage", "closed"};
    if (strcmp(key, "severity") == 0) return lex_parse_i64(value, 1, 10, &threat->severity);
    if (strcmp(key, "confidence") == 0) return lex_parse_i64(value, 0, 100, &threat->confidence);
    if (strcmp(key, "status") == 0) {
        if (!one_of(value, statuses, 3)) return ST_BAD_VALUE;
        strncpy(threat->status, value, sizeof(threat->status) - 1);
    } else if (strcmp(key, "source") == 0) {
        if (!one_of(value, sources, 4)) return ST_BAD_VALUE;
        strncpy(threat->source, value, sizeof(threat->source) - 1);
    } else if (strcmp(key, "category") == 0) {
        if (!one_of(value, categories, 5)) return ST_BAD_VALUE;
        strncpy(threat->category, value, sizeof(threat->category) - 1);
    } else return ST_SYNTAX;
    return ST_OK;
}

int dom_same(const DomThreat *left, const DomThreat *right) {
    return left->severity == right->severity && left->confidence == right->confidence &&
           strcmp(left->id, right->id) == 0 && strcmp(left->source, right->source) == 0 &&
           strcmp(left->category, right->category) == 0 && strcmp(left->status, right->status) == 0;
}
