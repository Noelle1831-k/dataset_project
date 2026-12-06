#include "app.h"

void cmd_add_site(State *state, const Tokens *args, Buffer *out) {
    Site site_record;
    HistoryEntry entry;
    const char *site_id;
    int rating = 0;
    int fee = 0;
    int duration = 0;
    buf_init(out);
    if (args->count != 7) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    site_id = args->tokens[1];
    if (!valid_id(site_id)) {
        buf_add(out, "ERR ARG");
        return;
    }
    if (!valid_country(args->tokens[2])) {
        buf_add(out, "ERR ARG");
        return;
    }
    if (!valid_kind(args->tokens[3])) {
        buf_add(out, "ERR KIND");
        return;
    }
    if (!parse_int(args->tokens[4], 0, 10000, &rating)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (!parse_int(args->tokens[5], 0, 1000000, &fee)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (!parse_int(args->tokens[6], 1, 100000, &duration)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (find_site(state, site_id) != NULL) {
        buf_add(out, "ERR DUP_ID");
        return;
    }
    if (state->site_count >= MAX_SITES) {
        buf_add(out, "ERR LIMIT");
        return;
    }
    copy_text(site_record.id, ID_MAX, site_id);
    copy_text(site_record.country, COUNTRY_MAX, args->tokens[2]);
    copy_text(site_record.kind, KIND_MAX, args->tokens[3]);
    site_record.rating = rating;
    site_record.fee = fee;
    site_record.duration = duration;
    add_site(state, &site_record);
    copy_text(entry.action, sizeof(entry.action), "ADD_SITE");
    copy_text(entry.site, ID_MAX, site_id);
    entry.trip[0] = '\0';
    entry.day = 0;
    entry.old_rating = 0;
    record(state, &entry);
    buf_add(out, "OK SITE ");
    buf_add(out, site_id);
}

void cmd_add_trip(State *state, const Tokens *args, Buffer *out) {
    Trip trip_record;
    HistoryEntry entry;
    const char *trip_id;
    int start_day = 0;
    int days = 0;
    int budget = 0;
    buf_init(out);
    if (args->count != 6) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    trip_id = args->tokens[1];
    if (!valid_id(trip_id)) {
        buf_add(out, "ERR ARG");
        return;
    }
    if (!valid_country(args->tokens[2])) {
        buf_add(out, "ERR ARG");
        return;
    }
    if (!parse_int(args->tokens[3], 0, 36500, &start_day)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (!parse_int(args->tokens[4], 1, 60, &days)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (!parse_int(args->tokens[5], 0, 100000000, &budget)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (find_trip(state, trip_id) != NULL) {
        buf_add(out, "ERR DUP_ID");
        return;
    }
    if (state->trip_count >= MAX_TRIPS) {
        buf_add(out, "ERR LIMIT");
        return;
    }
    copy_text(trip_record.id, ID_MAX, trip_id);
    copy_text(trip_record.country, COUNTRY_MAX, args->tokens[2]);
    trip_record.start = start_day;
    trip_record.days = days;
    trip_record.budget = budget;
    trip_record.visit_count = 0;
    add_trip(state, &trip_record);
    copy_text(entry.action, sizeof(entry.action), "ADD_TRIP");
    copy_text(entry.trip, ID_MAX, trip_id);
    entry.site[0] = '\0';
    entry.day = 0;
    entry.old_rating = 0;
    record(state, &entry);
    buf_add(out, "OK TRIP ");
    buf_add(out, trip_id);
}

void cmd_plan(State *state, const Tokens *args, Buffer *out) {
    Trip *trip;
    Site *site;
    HistoryEntry entry;
    Visit visit;
    int day = 0;
    int load;
    int total;
    buf_init(out);
    if (args->count != 4) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    trip = find_trip(state, args->tokens[1]);
    if (trip == NULL) {
        buf_add(out, "ERR NO_TRIP");
        return;
    }
    site = find_site(state, args->tokens[2]);
    if (site == NULL) {
        buf_add(out, "ERR NO_SITE");
        return;
    }
    if (!parse_int(args->tokens[3], 0, 59, &day)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    if (strcmp(site->country, trip->country) != 0) {
        buf_add(out, "ERR COUNTRY");
        return;
    }
    if (day >= trip->days) {
        buf_add(out, "ERR DAY");
        return;
    }
    if (find_visit(trip, site->id) >= 0) {
        buf_add(out, "ERR DUP_VISIT");
        return;
    }
    if (trip->visit_count >= MAX_VISITS) {
        buf_add(out, "ERR LIMIT");
        return;
    }
    load = day_load(state, trip, day);
    if (load + site->duration > 480) {
        buf_add(out, "ERR FULL");
        return;
    }
    total = spent(state, trip);
    if (total + site->fee > trip->budget) {
        buf_add(out, "ERR BUDGET");
        return;
    }
    copy_text(visit.site, ID_MAX, site->id);
    visit.day = day;
    trip->visits[trip->visit_count] = visit;
    trip->visit_count++;
    copy_text(entry.action, sizeof(entry.action), "PLAN");
    copy_text(entry.trip, ID_MAX, trip->id);
    copy_text(entry.site, ID_MAX, site->id);
    entry.day = day;
    entry.old_rating = 0;
    record(state, &entry);
    buf_add(out, "OK ");
    buf_add_int(out, visit_count(trip));
    buf_add(out, " ");
    buf_add_int(out, spent(state, trip));
}

void cmd_unplan(State *state, const Tokens *args, Buffer *out) {
    Trip *trip;
    HistoryEntry entry;
    int index;
    int day;
    buf_init(out);
    if (args->count != 3) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    trip = find_trip(state, args->tokens[1]);
    if (trip == NULL) {
        buf_add(out, "ERR NO_TRIP");
        return;
    }
    index = find_visit(trip, args->tokens[2]);
    if (index < 0) {
        buf_add(out, "ERR NO_VISIT");
        return;
    }
    day = trip->visits[index].day;
    while (index + 1 < trip->visit_count) {
        trip->visits[index] = trip->visits[index + 1];
        index++;
    }
    trip->visit_count--;
    copy_text(entry.action, sizeof(entry.action), "UNPLAN");
    copy_text(entry.trip, ID_MAX, trip->id);
    copy_text(entry.site, ID_MAX, args->tokens[2]);
    entry.day = day;
    entry.old_rating = 0;
    record(state, &entry);
    buf_add(out, "OK ");
    buf_add_int(out, visit_count(trip));
    buf_add(out, " ");
    buf_add_int(out, spent(state, trip));
}

void cmd_rate(State *state, const Tokens *args, Buffer *out) {
    Site *site;
    HistoryEntry entry;
    int rating = 0;
    buf_init(out);
    if (args->count != 3) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    site = find_site(state, args->tokens[1]);
    if (site == NULL) {
        buf_add(out, "ERR NO_SITE");
        return;
    }
    if (!parse_int(args->tokens[2], 0, 10000, &rating)) {
        buf_add(out, "ERR RANGE");
        return;
    }
    copy_text(entry.action, sizeof(entry.action), "RATE");
    copy_text(entry.site, ID_MAX, site->id);
    entry.trip[0] = '\0';
    entry.day = 0;
    entry.old_rating = site->rating;
    record(state, &entry);
    site->rating = rating;
    buf_add(out, "OK ");
    buf_add_int(out, rating);
}
