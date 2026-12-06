#include "app.h"

#define MAG_MIN 0LL
#define MAG_MAX 10000LL
#define RA_MIN 0LL
#define RA_MAX 360000LL
#define DEC_MIN (-90000LL)
#define DEC_MAX 90000LL

int journal_push(Store *store, int kind, const Star *star, const Star *previous);

static const char *parse_coords(char **tokens, int base,
                                long long *mag, long long *ra, long long *dec) {
    if (!parse_int_strict(tokens[base], mag)) {
        return "E_ARGS";
    }
    if (!parse_int_strict(tokens[base + 1], ra)) {
        return "E_ARGS";
    }
    if (!parse_int_strict(tokens[base + 2], dec)) {
        return "E_ARGS";
    }
    return NULL;
}

static int coords_valid(long long mag, long long ra, long long dec) {
    if (!in_range(mag, MAG_MIN, MAG_MAX)) {
        return 0;
    }
    if (!in_range(ra, RA_MIN, RA_MAX)) {
        return 0;
    }
    return in_range(dec, DEC_MIN, DEC_MAX);
}

const char *apply_add(Store *store, char **tokens, int n) {
    Star star;
    long long mag = 0;
    long long ra = 0;
    long long dec = 0;
    if (n != 7) {
        return "E_ARGS";
    }
    if (!valid_token(tokens[1], SK_ID_MAX) || !valid_token(tokens[2], SK_NAME_MAX)) {
        return "E_ARGS";
    }
    if (parse_coords(tokens, 3, &mag, &ra, &dec) != NULL) {
        return "E_ARGS";
    }
    if (!valid_token(tokens[6], SK_CONS_MAX)) {
        return "E_ARGS";
    }
    if (!coords_valid(mag, ra, dec)) {
        return "E_DOMAIN";
    }
    if (store_find(store, tokens[1]) >= 0) {
        return "E_DUP";
    }
    memset(&star, 0, sizeof(Star));
    copy_text(star.sid, sizeof(star.sid), tokens[1]);
    copy_text(star.name, sizeof(star.name), tokens[2]);
    copy_text(star.cons, sizeof(star.cons), tokens[6]);
    star.mag = mag;
    star.ra = ra;
    star.dec = dec;
    store_add(store, &star);
    journal_push(store, SK_KIND_ADD, &star, NULL);
    return NULL;
}

const char *apply_update(Store *store, char **tokens, int n) {
    long long mag = 0;
    long long ra = 0;
    long long dec = 0;
    if (n != 6) {
        return "E_ARGS";
    }
    if (!valid_token(tokens[1], SK_ID_MAX) || !valid_token(tokens[5], SK_CONS_MAX)) {
        return "E_ARGS";
    }
    if (parse_coords(tokens, 2, &mag, &ra, &dec) != NULL) {
        return "E_ARGS";
    }
    if (!coords_valid(mag, ra, dec)) {
        return "E_DOMAIN";
    }
    int index = store_find(store, tokens[1]);
    if (index < 0) {
        return "E_MISSING";
    }
    Star snapshot = store->stars[index];
    store->stars[index].mag = mag;
    store->stars[index].ra = ra;
    store->stars[index].dec = dec;
    copy_text(store->stars[index].cons, sizeof(store->stars[index].cons), tokens[5]);
    journal_push(store, SK_KIND_UPDATE, &store->stars[index], &snapshot);
    return NULL;
}

const char *apply_delete(Store *store, char **tokens, int n) {
    if (n != 2) {
        return "E_ARGS";
    }
    if (!valid_token(tokens[1], SK_ID_MAX)) {
        return "E_ARGS";
    }
    int index = store_find(store, tokens[1]);
    if (index < 0) {
        return "E_MISSING";
    }
    Star snapshot = store->stars[index];
    store_remove(store, tokens[1]);
    journal_push(store, SK_KIND_DEL, &snapshot, NULL);
    return NULL;
}
