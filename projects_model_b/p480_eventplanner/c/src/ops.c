#include "common.h"

static const char *const EVENT_REQ[] = {"TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"};
static const char *const EVENT_OPT[] = {"PREFS"};
static const char *const VENDOR_REQ[] = {"CAT", "FEE", "CAP", "RATING"};

const char *ops_register(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    if (ntok < 2) return "ERR ARG";
    Event event;
    char id[ID_LEN];
    const char *err = lex_id(toks[1], id);
    if (err != NULL) return err;
    KV kv[12]; int nkv = 0;
    if ((err = lex_parse_kv(toks, 2, ntok, kv, &nkv)) != NULL) return err;
    if ((err = lex_check(kv, nkv, EVENT_REQ, 5, EVENT_OPT, 1)) != NULL) return err;
    if ((err = dom_event(kv, nkv, &event)) != NULL) return err;
    snprintf(event.id, ID_LEN, "%s", id);
    if (reg_event(reg, id) != NULL) return "ERR DUP";
    Frame frame; reg_snapshot(reg, &frame); jrn_record(journal, &frame);
    if (reg_add_event(reg, &event) != 0) return "ERR RANGE";
    printf("OK REGISTER %s\n", id);
    return NULL;
}

const char *ops_vendor(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    if (ntok < 2) return "ERR ARG";
    Vendor vendor;
    char id[ID_LEN];
    const char *err = lex_id(toks[1], id);
    if (err != NULL) return err;
    KV kv[12]; int nkv = 0;
    if ((err = lex_parse_kv(toks, 2, ntok, kv, &nkv)) != NULL) return err;
    if ((err = lex_check(kv, nkv, VENDOR_REQ, 4, NULL, 0)) != NULL) return err;
    if ((err = dom_vendor(kv, nkv, &vendor)) != NULL) return err;
    snprintf(vendor.id, ID_LEN, "%s", id);
    if (reg_vendor(reg, id) != NULL) return "ERR DUP";
    Frame frame; reg_snapshot(reg, &frame); jrn_record(journal, &frame);
    if (reg_add_vendor(reg, &vendor) != 0) return "ERR RANGE";
    printf("OK VENDOR %s\n", id);
    return NULL;
}

const char *ops_recommend(Registry *reg, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    if (ntok < 2) return "ERR ARG";
    char id[ID_LEN];
    const char *err = lex_id(toks[1], id);
    if (err != NULL) return err;
    KV kv[12]; int nkv = 0;
    if ((err = lex_parse_kv(toks, 2, ntok, kv, &nkv)) != NULL) return err;
    static const char *const opt[] = {"CAT"};
    if ((err = lex_check(kv, nkv, NULL, 0, opt, 1)) != NULL) return err;
    Event *event = reg_event(reg, id);
    if (event == NULL) return "ERR NOTFOUND";
    int mask = event->pref_mask;
    if (lex_get(kv, nkv, "CAT") != NULL) {
        int cat = 0;
        if ((err = lex_enum(lex_get(kv, nkv, "CAT"), CAT_NAMES, CAT_COUNT, &cat)) != NULL) return err;
        mask = 1 << cat;
    }
    if (mask == 0) mask = (1 << CAT_COUNT) - 1;
    int matched = 0, total = 0;
    for (int cat = 0; cat < CAT_COUNT; cat++) {
        if ((mask & (1 << cat)) == 0) continue;
        total++;
        Vendor *best = srch_pick_best(reg, event, cat);
        if (best != NULL) matched++;
        met_render_rec(cat, best, best == NULL ? 0 : dom_score(event, best));
    }
    printf("OK RECOMMEND %d %d\n", matched, total);
    return NULL;
}

const char *ops_book(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    if (ntok < 2) return "ERR ARG";
    char id[ID_LEN];
    const char *err = lex_id(toks[1], id);
    if (err != NULL) return err;
    KV kv[12]; int nkv = 0;
    if ((err = lex_parse_kv(toks, 2, ntok, kv, &nkv)) != NULL) return err;
    static const char *const req[] = {"VENDOR"};
    if ((err = lex_check(kv, nkv, req, 1, NULL, 0)) != NULL) return err;
    Event *event = reg_event(reg, id);
    if (event == NULL) return "ERR NOTFOUND";
    Vendor *vendor = reg_vendor(reg, lex_get(kv, nkv, "VENDOR"));
    if (vendor == NULL) return "ERR NOTFOUND";
    if (reg_is_booked(reg, id, vendor->id) || reg_category_booked(reg, id, vendor->cat)) return "ERR DUP";
    if (vendor->capacity < event->guests) return "ERR CAPACITY";
    int64_t spent = reg_spent(reg, id);
    if (spent + vendor->fee > event->budget) return "ERR BUDGET";
    Frame frame; reg_snapshot(reg, &frame); jrn_record(journal, &frame);
    Booking booking; snprintf(booking.eid, ID_LEN, "%s", id); snprintf(booking.vid, ID_LEN, "%s", vendor->id);
    booking.cat = vendor->cat; booking.fee = vendor->fee;
    reg_add_booking(reg, &booking);
    printf("OK BOOK %s %s remain=%" PRId64 "\n", id, vendor->id, event->budget - spent - vendor->fee);
    return NULL;
}

const char *ops_filter(Registry *reg, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    KV kv[12]; int nkv = 0;
    const char *err = lex_parse_kv(toks, 1, ntok, kv, &nkv);
    if (err != NULL) return err;
    static const char *const req[] = {"CAT"};
    static const char *const opt[] = {"MAXFEE", "MINRATING", "MINCAP", "SORT"};
    if ((err = lex_check(kv, nkv, req, 1, opt, 4)) != NULL) return err;
    int cat = 0;
    if ((err = lex_enum(lex_get(kv, nkv, "CAT"), CAT_NAMES, CAT_COUNT, &cat)) != NULL) return err;
    int64_t maxfee = 0; bool has_fee = lex_get(kv, nkv, "MAXFEE") != NULL;
    if (has_fee && (err = lex_int(lex_get(kv, nkv, "MAXFEE"), 0, 100000000, &maxfee)) != NULL) return err;
    int64_t number = 0; bool has_rating = lex_get(kv, nkv, "MINRATING") != NULL;
    if (has_rating && (err = lex_int(lex_get(kv, nkv, "MINRATING"), 0, 100, &number)) != NULL) return err;
    int minrating = (int)number;
    number = 0; bool has_cap = lex_get(kv, nkv, "MINCAP") != NULL;
    if (has_cap && (err = lex_int(lex_get(kv, nkv, "MINCAP"), 0, 10000, &number)) != NULL) return err;
    int mincap = (int)number;
    int mode = SORT_FEE;
    if (lex_get(kv, nkv, "SORT") != NULL &&
        (err = lex_enum(lex_get(kv, nkv, "SORT"), SORT_NAMES, SORT_COUNT, &mode)) != NULL) return err;
    Vendor *rows[MAX_VENDORS];
    int count = srch_filter(reg, cat, has_fee, maxfee, has_rating, minrating, has_cap, mincap,
                            mode, rows, MAX_VENDORS);
    for (int i = 0; i < count; i++) met_render_vendor(rows[i]);
    printf("OK FILTER %d\n", count);
    return NULL;
}

const char *ops_report(Registry *reg, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    if (ntok != 2) return "ERR ARG";
    char id[ID_LEN];
    const char *err = lex_id(toks[1], id);
    if (err != NULL) return err;
    Event *event = reg_event(reg, id);
    if (event == NULL) return "ERR NOTFOUND";
    if ((err = met_report(reg, event)) != NULL) return err;
    printf("OK REPORT %s\n", id);
    return NULL;
}

const char *ops_rollback(Registry *reg, Journal *journal, char toks[MAX_TOKENS][TOKEN_LEN], int ntok) {
    if (ntok != 2) return "ERR ARG";
    int64_t count = 0;
    const char *err = lex_int(toks[1], 1, 1000000, &count);
    if (err != NULL) return err;
    if ((err = jrn_rollback(journal, reg, (int)count)) != NULL) return err;
    printf("OK ROLLBACK %" PRId64 " depth=%d\n", count, journal->depth);
    return NULL;
}
