#include "app.h"

/* State transitions: create, update and delete trip records. */

static const char *validate_pair(const char *s_budget, const char *s_score,
                                 long long *budget, int *score) {
    long long raw_budget = 0;
    if (!parse_bounded(s_budget, 0, MAX_BUDGET, &raw_budget)) {
        return "BUDGET";
    }
    long long raw_score = 0;
    if (!parse_bounded(s_score, 0, MAX_SCORE, &raw_score)) {
        return "SCORE";
    }
    *budget = raw_budget;
    *score = (int)raw_score;
    return NULL;
}

const char *mut_add(Store *store, char args[][MAX_TOKEN], int nargs) {
    const char *tid = args[0];
    const char *dest = args[1];
    if (!valid_token(tid, ID_MAX)) {
        return "ID";
    }
    if (!valid_token(dest, DEST_MAX)) {
        return "DEST";
    }
    long long start = 0;
    long long end = 0;
    if (!parse_bounded(args[2], 0, MAX_DAY, &start)) {
        return "RANGE";
    }
    if (!parse_bounded(args[3], 0, MAX_DAY, &end)) {
        return "RANGE";
    }
    if (start > end) {
        return "RANGE";
    }
    long long budget = 0;
    int score = 0;
    const char *err = validate_pair(args[4], args[5], &budget, &score);
    if (err != NULL) {
        return err;
    }
    const char *act_text = nargs == 8 ? args[7] : "-";
    Trip trip;
    memset(&trip, 0, sizeof(trip));
    bool ok = false;
    int nacts = parse_activities(act_text, trip.acts, &ok);
    if (!ok) {
        return "ACT";
    }
    if (find_index(store, tid) >= 0) {
        return "EXISTS";
    }
    if (store->count >= MAX_TRIPS) {
        return "CAPACITY";
    }
    hist_push(store);
    strcpy(trip.id, tid);
    strcpy(trip.dest, dest);
    trip.start = (int)start;
    trip.end = (int)end;
    trip.budget = budget;
    trip.score = score;
    trip.nacts = nacts;
    add_trip(store, &trip);
    return NULL;
}

const char *mut_upd(Store *store, char args[][MAX_TOKEN], int nargs) {
    const char *tid = args[0];
    (void)nargs;
    if (!valid_token(tid, ID_MAX)) {
        return "ID";
    }
    long long budget = 0;
    int score = 0;
    const char *err = validate_pair(args[1], args[2], &budget, &score);
    if (err != NULL) {
        return err;
    }
    Trip *trip = get_trip(store, tid);
    if (trip == NULL) {
        return "MISSING";
    }
    hist_push(store);
    trip->budget = budget;
    trip->score = score;
    return NULL;
}

const char *mut_del(Store *store, char args[][MAX_TOKEN], int nargs) {
    const char *tid = args[0];
    (void)nargs;
    if (!valid_token(tid, ID_MAX)) {
        return "ID";
    }
    int idx = find_index(store, tid);
    if (idx < 0) {
        return "MISSING";
    }
    hist_push(store);
    remove_at(store, idx);
    return NULL;
}
