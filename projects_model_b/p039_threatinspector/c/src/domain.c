#include "common.h"

const char *const KIND_VALUES[] = {"FILE", "APP", "PROCESS", NULL};
const char *const VERDICT_VALUES[] = {"CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE", NULL};
const char *const BAND_VALUES[] = {"LOW", "GUARDED", "HIGH", "CRITICAL", NULL};

static bool value_in_list(const char *value, const char *const values[]) {
    for (int i = 0; values[i] != NULL; i += 1) {
        if (strcmp(value, values[i]) == 0) return true;
    }
    return false;
}

bool dom_valid_id(const char *value) {
    const size_t length = strlen(value);
    if (length < 1 || length > 32) return false;
    for (const char *ch = value; *ch != '\0'; ch += 1) {
        const unsigned char plain = (unsigned char)*ch;
        if (!isalnum(plain) && *ch != '_' && *ch != '-') return false;
    }
    return true;
}

bool dom_valid_name(const char *value) {
    const size_t length = strlen(value);
    if (length < 1 || length > 40) return false;
    for (const char *ch = value; *ch != '\0'; ch += 1) {
        const unsigned char plain = (unsigned char)*ch;
        if (!isalnum(plain) && *ch != '.' && *ch != '_'
                && *ch != '-' && *ch != '/') {
            return false;
        }
    }
    return true;
}

StatusCode dom_normalize_enum(const char *raw, const char *const values[],
                              StatusCode bad_status, char *out,
                              size_t out_size) {
    char upper[64];
    if (strlen(raw) >= sizeof(upper)) return bad_status;
    strcpy(upper, raw);
    for (char *ch = upper; *ch != '\0'; ch += 1) {
        *ch = (char)toupper((unsigned char)*ch);
    }
    if (!value_in_list(upper, values)) return bad_status;
    if (strlen(upper) >= out_size) return bad_status;
    strcpy(out, upper);
    return ST_OK;
}

const char *dom_risk_band(int64_t score) {
    if (score >= 8000) return BAND_VALUES[3];
    if (score >= 5000) return BAND_VALUES[2];
    if (score >= 2000) return BAND_VALUES[1];
    return BAND_VALUES[0];
}

const char *dom_action_for(const char *verdict) {
    if (strcmp(verdict, "RANSOMWARE") == 0) return "BLOCK";
    if (strcmp(verdict, "MALWARE") == 0) return "QUARANTINE";
    if (strcmp(verdict, "SUSPECT") == 0) return "REVIEW";
    return "ALLOW";
}

bool dom_is_alert(const ThreatRecord *record) {
    return strcmp(record->verdict, "MALWARE") == 0
        || strcmp(record->verdict, "RANSOMWARE") == 0
        || record->score >= 8000;
}

StatusCode dom_build_record(const char *id, const char *name, const char *kind,
                            int64_t score, const char *verdict,
                            ThreatRecord *out) {
    if (!dom_valid_id(id)) return ST_ID;
    if (!dom_valid_name(name)) return ST_NAME;
    if (!value_in_list(kind, KIND_VALUES)) return ST_KIND;
    if (score < 0 || score > 10000) return ST_SCORE;
    if (!value_in_list(verdict, VERDICT_VALUES)) return ST_VERDICT;
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id, sizeof(out->id) - 1);
    strncpy(out->name, name, sizeof(out->name) - 1);
    strncpy(out->kind, kind, sizeof(out->kind) - 1);
    out->score = score;
    strncpy(out->verdict, verdict, sizeof(out->verdict) - 1);
    return ST_OK;
}
