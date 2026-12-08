#include "common.h"

const char *const STATUS_WEAK = "WEAK";
const char *const STATUS_FAIR = "FAIR";
const char *const STATUS_STRONG = "STRONG";
const char *const STATUS_EXPIRED = "EXPIRED";

bool dom_valid_label(const char *text, size_t limit) {
    size_t index = 0;
    if (text == NULL || text[0] == '\0' || strlen(text) > limit) {
        return false;
    }
    for (; text[index] != '\0'; ++index) {
        bool alpha = (text[index] >= 'a' && text[index] <= 'z') ||
                     (text[index] >= 'A' && text[index] <= 'Z');
        bool digit = text[index] >= '0' && text[index] <= '9';
        if (!alpha && !digit && text[index] != '_' && text[index] != '-') {
            return false;
        }
    }
    return true;
}

int64_t dom_strength_score(int64_t length, int64_t upper, int64_t lower,
                           int64_t digits, int64_t symbols, int64_t age) {
    int64_t parts[4] = {upper, lower, digits, symbols};
    int64_t classes = 0;
    int64_t variety = 0;
    int64_t raw;
    int64_t penalty;
    int index;
    for (index = 0; index < 4; ++index) {
        if (parts[index] > 0) {
            classes += 1;
            if (variety == 0 || parts[index] < variety) {
                variety = parts[index];
            }
        }
    }
    if (variety > 10) {
        variety = 10;
    }
    raw = 180 * (length < 40 ? length : 40) + 500 * classes + 120 * variety;
    if (raw > 10000) {
        raw = 10000;
    }
    penalty = age > 45 ? (age - 45) * 6 : 0;
    return raw > penalty ? raw - penalty : 0;
}

const char *dom_derive_status(int64_t score, int64_t age) {
    if (age > 90) {
        return STATUS_EXPIRED;
    }
    if (score < 3500) {
        return STATUS_WEAK;
    }
    if (score < 7000) {
        return STATUS_FAIR;
    }
    return STATUS_STRONG;
}

bool dom_build_record(const char *ident, const char *service, int64_t upper,
                      int64_t lower, int64_t digits, int64_t symbols,
                      int64_t age, int64_t version, Record *out) {
    int64_t parts[4] = {upper, lower, digits, symbols};
    int64_t length = upper + lower + digits + symbols;
    int index;
    if (!dom_valid_label(ident, 32) || !dom_valid_label(service, 24)) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    for (index = 0; index < 4; ++index) {
        if (parts[index] < 0 || parts[index] > DOM_MAX_LENGTH) {
            err_set(ST_RANGE, "RANGE");
            return false;
        }
    }
    if (length < 1 || length > DOM_MAX_LENGTH || age < 0 || age > DOM_MAX_AGE) {
        err_set(ST_RANGE, "RANGE");
        return false;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->ident, ident);
    strcpy(out->service, service);
    out->upper = upper;
    out->lower = lower;
    out->digits = digits;
    out->symbols = symbols;
    out->age = age;
    out->score = dom_strength_score(length, upper, lower, digits, symbols, age);
    out->status = dom_derive_status(out->score, age);
    out->version = version;
    out->active = true;
    return true;
}

bool dom_policy_ok(const Record *record) {
    int64_t length = record->upper + record->lower + record->digits +
                     record->symbols;
    int64_t classes = 0;
    if (record->upper > 0) {
        classes += 1;
    }
    if (record->lower > 0) {
        classes += 1;
    }
    if (record->digits > 0) {
        classes += 1;
    }
    if (record->symbols > 0) {
        classes += 1;
    }
    return record->score >= 6000 && length >= 10 && classes >= 3 &&
           record->age <= 90;
}
