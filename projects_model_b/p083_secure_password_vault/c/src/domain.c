#include "common.h"

const char *dom_grade_for(int64_t score) {
    if (score >= 7500) return "STRONG";
    if (score >= 5500) return "GOOD";
    if (score >= 3500) return "FAIR";
    if (score >= 1500) return "WEAK";
    return "CRITICAL";
}

bool dom_grade_valid(const char *value) {
    return strcmp(value, "STRONG") == 0 || strcmp(value, "GOOD") == 0
        || strcmp(value, "FAIR") == 0 || strcmp(value, "WEAK") == 0
        || strcmp(value, "CRITICAL") == 0;
}

void dom_analyze(const char *secret, Analysis *out) {
    static const char *common[] = {"password", "123456", "qwerty", "admin",
                                   "letmein", "welcome", "secret", "abc123"};
    int seen[256] = {0};
    int64_t lower = 0, upper = 0, digit = 0;
    out->length = (int64_t)strlen(secret);
    for (int i = 0; secret[i]; ++i) {
        char ch = secret[i];
        seen[(unsigned char)ch] = 1;
        if (ch >= 'a' && ch <= 'z') lower++;
        else if (ch >= 'A' && ch <= 'Z') upper++;
        else if (ch >= '0' && ch <= '9') digit++;
    }
    int64_t symbol = out->length - lower - upper - digit;
    out->classes = (lower > 0) + (upper > 0) + (digit > 0) + (symbol > 0);
    out->unique = 0;
    for (int i = 0; i < 256; ++i) if (seen[i]) out->unique++;
    out->repeats = out->length - out->unique;
    char folded[65];
    for (int i = 0; secret[i]; ++i) folded[i] = (char)tolower((unsigned char)secret[i]);
    folded[out->length] = '\0';
    out->common = 0;
    for (size_t i = 0; i < sizeof(common) / sizeof(common[0]); ++i) {
        if (strcmp(folded, common[i]) == 0) out->common = 1;
    }
    int64_t repeat_penalty = out->repeats * 35;
    if (repeat_penalty > 1200) repeat_penalty = 1200;
    int64_t short_penalty = out->length < 8 ? (8 - out->length) * 150 : 0;
    int64_t bonus = out->classes == 4 && out->length >= 12 ? 500 : 0;
    int64_t length_points = (out->length < 32 ? out->length : 32) * 120;
    int64_t unique_points = (out->unique < 24 ? out->unique : 24) * 80;
    out->strength = length_points + out->classes * 420 + unique_points + bonus
        - repeat_penalty - short_penalty - out->common * 2000;
    if (out->strength < 0) out->strength = 0;
    if (out->strength > 10000) out->strength = 10000;
    snprintf(out->grade, sizeof(out->grade), "%s", dom_grade_for(out->strength));
}

void dom_make_entry(Entry *out, const char *ident, const char *vault,
                    const char *service, const char *secret, int64_t version) {
    Analysis facts;
    memset(out, 0, sizeof(*out));
    snprintf(out->ident, sizeof(out->ident), "%s", ident);
    snprintf(out->vault, sizeof(out->vault), "%s", vault);
    snprintf(out->service, sizeof(out->service), "%s", service);
    snprintf(out->secret, sizeof(out->secret), "%s", secret);
    dom_analyze(secret, &facts);
    out->strength = facts.strength;
    snprintf(out->grade, sizeof(out->grade), "%s", facts.grade);
    out->version = version;
}
