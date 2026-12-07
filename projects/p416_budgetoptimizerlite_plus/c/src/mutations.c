#include "app.h"

static int limit_present(Store *s, const char *cat) {
    for (int i = 0; i < MAX_LIMITS; i += 1) {
        if (s->limits[i].used && strcmp(s->limits[i].cat, cat) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *do_add(Store *s, char *toks[], int ntok) {
    if (ntok != 6) {
        return "E_ARG";
    }
    if (!valid_id(toks[1])) {
        return "E_ID";
    }
    char kind[4];
    if (!parse_kind(toks[2], kind)) {
        return "E_KIND";
    }
    if (!valid_category(toks[3])) {
        return "E_CAT";
    }
    long long amount = 0;
    if (!parse_amount(toks[4], &amount)) {
        return "E_AMOUNT";
    }
    int day = 0;
    if (!parse_day(toks[5], &day)) {
        return "E_DAY";
    }
    if (entity_find(s, toks[1]) != NULL) {
        return "E_DUP";
    }
    Entity ent;
    ent.used = 1;
    snprintf(ent.eid, ID_MAX, "%s", toks[1]);
    snprintf(ent.kind, sizeof(ent.kind), "%s", kind);
    snprintf(ent.cat, CAT_MAX, "%s", toks[3]);
    ent.amount = amount;
    ent.day = day;
    if (!store_insert(s, &ent)) {
        return "E_CAP";
    }
    hist_push_add(s, &ent);
    return NULL;
}

const char *do_update(Store *s, char *toks[], int ntok) {
    if (ntok != 6) {
        return "E_ARG";
    }
    if (!valid_id(toks[1])) {
        return "E_ID";
    }
    Entity *old = entity_find(s, toks[1]);
    if (old == NULL) {
        return "E_ID";
    }
    char kind[4];
    if (!parse_kind(toks[2], kind)) {
        return "E_KIND";
    }
    if (!valid_category(toks[3])) {
        return "E_CAT";
    }
    long long amount = 0;
    if (!parse_amount(toks[4], &amount)) {
        return "E_AMOUNT";
    }
    int day = 0;
    if (!parse_day(toks[5], &day)) {
        return "E_DAY";
    }
    Entity before = *old;
    hist_push_update(s, &before);
    snprintf(old->kind, sizeof(old->kind), "%s", kind);
    snprintf(old->cat, CAT_MAX, "%s", toks[3]);
    old->amount = amount;
    old->day = day;
    return NULL;
}

const char *do_del(Store *s, char *toks[], int ntok) {
    if (ntok != 3) {
        return "E_ARG";
    }
    if (!valid_id(toks[1])) {
        return "E_ID";
    }
    Entity *ent = entity_find(s, toks[1]);
    if (ent == NULL) {
        return "E_ID";
    }
    Entity before = *ent;
    hist_push_del(s, &before);
    store_remove(s, toks[1]);
    return NULL;
}

const char *do_limit(Store *s, char *toks[], int ntok) {
    if (ntok != 3) {
        return "E_ARG";
    }
    if (!valid_category(toks[1])) {
        return "E_CAT";
    }
    long long cents = 0;
    if (!parse_limit(toks[2], &cents)) {
        return "E_AMOUNT";
    }
    int had = limit_present(s, toks[1]);
    long long old = limit_of(s, toks[1]);
    hist_push_limit(s, toks[1], old, had);
    if (!limit_set(s, toks[1], cents)) {
        s->histLen -= 1;
        return "E_CAP";
    }
    return NULL;
}
