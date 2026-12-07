#include "common.h"

const char *CAT_NAMES[CAT_COUNT] = {"caterer", "decorator", "entertainment", "photographer"};
const char *TYPE_NAMES[TYPE_COUNT] = {"conference", "party", "wedding"};
const char *SORT_NAMES[SORT_COUNT] = {"fee", "rating", "id"};
static const int MONTH_LENGTHS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static int dom_days(int year, int month) {
    if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) return 29;
    return MONTH_LENGTHS[month - 1];
}

const char *dom_date(const char *text, int *out) {
    if (text == NULL || strlen(text) != 8) return "ERR TYPE";
    for (int i = 0; i < 8; i++) if (!isdigit((unsigned char)text[i])) return "ERR TYPE";
    int year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 + (text[2] - '0') * 10 + (text[3] - '0');
    int month = (text[4] - '0') * 10 + (text[5] - '0');
    int day = (text[6] - '0') * 10 + (text[7] - '0');
    if (year < 2000 || year > 2099 || month < 1 || month > 12) return "ERR RANGE";
    if (day < 1 || day > dom_days(year, month)) return "ERR RANGE";
    *out = year * 10000 + month * 100 + day;
    return NULL;
}

const char *dom_event(const KV kv[], int nkv, Event *out) {
    static const char *const req[] = {"TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"};
    static const char *const opt[] = {"PREFS"};
    const char *err = lex_check(kv, nkv, req, 5, opt, 1);
    if (err != NULL) return err;
    if ((err = lex_enum(lex_get(kv, nkv, "TYPE"), TYPE_NAMES, TYPE_COUNT, &out->etype)) != NULL) return err;
    int64_t number = 0;
    if ((err = lex_int(lex_get(kv, nkv, "GUESTS"), 1, 10000, &number)) != NULL) return err;
    out->guests = (int)number;
    if ((err = lex_int(lex_get(kv, nkv, "BUDGET"), 1, 100000000, &out->budget)) != NULL) return err;
    if ((err = dom_date(lex_get(kv, nkv, "DATE"), &out->date)) != NULL) return err;
    const char *venue = lex_get(kv, nkv, "VENUE");
    if (strlen(venue) > 20 || strlen(venue) >= VENUE_LEN) return "ERR ARG";
    snprintf(out->venue, VENUE_LEN, "%s", venue);
    out->pref_mask = 0;
    const char *prefs = lex_get(kv, nkv, "PREFS");
    if (prefs != NULL && (err = lex_cats(prefs, &out->pref_mask)) != NULL) return err;
    return NULL;
}

const char *dom_vendor(const KV kv[], int nkv, Vendor *out) {
    static const char *const req[] = {"CAT", "FEE", "CAP", "RATING"};
    const char *err = lex_check(kv, nkv, req, 4, NULL, 0);
    if (err != NULL) return err;
    if ((err = lex_enum(lex_get(kv, nkv, "CAT"), CAT_NAMES, CAT_COUNT, &out->cat)) != NULL) return err;
    if ((err = lex_int(lex_get(kv, nkv, "FEE"), 0, 100000000, &out->fee)) != NULL) return err;
    int64_t number = 0;
    if ((err = lex_int(lex_get(kv, nkv, "CAP"), 0, 10000, &number)) != NULL) return err;
    out->capacity = (int)number;
    if ((err = lex_int(lex_get(kv, nkv, "RATING"), 0, 100, &number)) != NULL) return err;
    out->rating = (int)number;
    return NULL;
}

int dom_score(const Event *event, const Vendor *vendor) {
    int64_t allowance = event->budget / CAT_COUNT;
    int budget_fit = vendor->fee <= allowance ? 100 : (int)((allowance * 100) / (vendor->fee > 1 ? vendor->fee : 1));
    int cap_fit = vendor->capacity >= event->guests ? 100 : (vendor->capacity * 100) / event->guests;
    return (budget_fit * 30 + cap_fit * 30 + vendor->rating * 40) / 100;
}
