#include "common.h"

const char *const kStatusNames[STAT_COUNT] = {"PENDING", "PASS", "FAIL", "SKIP", "BLOCK"};

static int64_t priority_weight(int priority) {
    static const int64_t weights[5] = {10000, 8000, 6000, 4000, 2000};
    if (priority < 1 || priority > 5) {
        return 0;
    }
    return weights[priority - 1];
}

static int64_t status_factor(CaseStatus status) {
    switch (status) {
        case STAT_PASS:
            return 100;
        case STAT_SKIP:
            return 50;
        case STAT_BLOCK:
            return 25;
        default:
            return 0;
    }
}

int64_t dom_score(const TestCase *item) {
    return priority_weight(item->priority) * status_factor(item->status) / 100;
}

bool dom_status_from_token(const char *token, CaseStatus *out) {
    char upper[TOKEN_MAX];
    lex_upper_copy(token, upper);
    for (int index = 0; index < STAT_COUNT; ++index) {
        if (strcmp(upper, kStatusNames[index]) == 0) {
            *out = (CaseStatus)index;
            return true;
        }
    }
    return false;
}

bool dom_build_case(const char *id, const char *suite, const char *priority_token,
                    const char *duration_token, TestCase *out, char *err) {
    if (!lex_is_name(id) || !lex_is_name(suite)) {
        strcpy(err, "ARG");
        return false;
    }
    int64_t priority = 0;
    int64_t duration = 0;
    LexCode code = lex_decode_int(priority_token, 1, 5, &priority);
    if (code != LEX_OK) {
        strcpy(err, lex_code_name(code));
        return false;
    }
    code = lex_decode_int(duration_token, 0, 60000, &duration);
    if (code != LEX_OK) {
        strcpy(err, lex_code_name(code));
        return false;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->suite, suite);
    out->priority = (int)priority;
    out->duration_ms = duration;
    out->status = STAT_PENDING;
    out->attempts = 0;
    return true;
}
