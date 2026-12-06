#include "app.h"

typedef struct {
    int day;
    Site site;
} QueryRow;

static int row_before(const QueryRow *left, const QueryRow *right) {
    if (left->day != right->day) {
        return left->day < right->day;
    }
    if (left->site.rating != right->site.rating) {
        return left->site.rating > right->site.rating;
    }
    return strcmp(left->site.id, right->site.id) < 0;
}

static int site_before(const Site *left, const Site *right) {
    if (left->rating != right->rating) {
        return left->rating > right->rating;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_rows(QueryRow *rows, int count) {
    int i;
    for (i = 1; i < count; i++) {
        QueryRow key = rows[i];
        int j = i;
        while (j > 0 && row_before(&key, &rows[j - 1])) {
            rows[j] = rows[j - 1];
            j--;
        }
        rows[j] = key;
    }
}

static void sort_sites(Site *sites, int count) {
    int i;
    for (i = 1; i < count; i++) {
        Site key = sites[i];
        int j = i;
        while (j > 0 && site_before(&key, &sites[j - 1])) {
            sites[j] = sites[j - 1];
            j--;
        }
        sites[j] = key;
    }
}

void cmd_query(State *state, const Tokens *args, Buffer *out) {
    Trip *trip;
    QueryRow rows[MAX_VISITS];
    int count = 0;
    int i;
    buf_init(out);
    if (args->count != 2) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    trip = find_trip(state, args->tokens[1]);
    if (trip == NULL) {
        buf_add(out, "ERR NO_TRIP");
        return;
    }
    buf_add(out, "TRIP ");
    buf_add(out, trip->id);
    buf_add(out, " ");
    buf_add(out, trip->country);
    buf_add(out, " ");
    buf_add_int(out, trip->days);
    buf_add(out, " ");
    buf_add_int(out, spent(state, trip));
    buf_add(out, " ");
    buf_add_int(out, visit_count(trip));
    for (i = 0; i < trip->visit_count; i++) {
        Site *site = find_site(state, trip->visits[i].site);
        if (site == NULL) {
            continue;
        }
        rows[count].day = trip->visits[i].day;
        rows[count].site = *site;
        count++;
    }
    sort_rows(rows, count);
    for (i = 0; i < count; i++) {
        buf_add(out, "\nV ");
        buf_add_int(out, rows[i].day);
        buf_add(out, " ");
        buf_add(out, rows[i].site.id);
        buf_add(out, " ");
        buf_add(out, rows[i].site.kind);
        buf_add(out, " ");
        buf_add_int(out, rows[i].site.rating);
        buf_add(out, " ");
        buf_add_int(out, rows[i].site.fee);
        buf_add(out, " ");
        buf_add_int(out, rows[i].site.duration);
    }
}

void cmd_find(State *state, const Tokens *args, Buffer *out) {
    Site matched[MAX_SITES];
    int count = 0;
    int i;
    int max_fee = 0;
    int min_rating = 0;
    buf_init(out);
    if (args->count != 5) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    if (!valid_country(args->tokens[1])) {
        buf_add(out, "ERR ARG");
        return;
    }
    if (strcmp(args->tokens[2], "*") != 0 && !valid_kind(args->tokens[2])) {
        buf_add(out, "ERR KIND");
        return;
    }
    if (!parse_int(args->tokens[3], 0, 100000000, &max_fee)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (!parse_int(args->tokens[4], 0, 10000, &min_rating)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    for (i = 0; i < state->site_count; i++) {
        Site *site = &state->sites[i];
        if (strcmp(site->country, args->tokens[1]) != 0) {
            continue;
        }
        if (strcmp(args->tokens[2], "*") != 0 && strcmp(site->kind, args->tokens[2]) != 0) {
            continue;
        }
        if (site->fee > max_fee || site->rating < min_rating) {
            continue;
        }
        matched[count] = *site;
        count++;
    }
    sort_sites(matched, count);
    buf_add(out, "FIND ");
    buf_add_int(out, count);
    for (i = 0; i < count; i++) {
        buf_add(out, "\nF ");
        buf_add(out, matched[i].id);
        buf_add(out, " ");
        buf_add_int(out, matched[i].rating);
        buf_add(out, " ");
        buf_add_int(out, matched[i].fee);
        buf_add(out, " ");
        buf_add_int(out, matched[i].duration);
    }
}
