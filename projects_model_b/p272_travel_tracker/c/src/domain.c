#include "common.h"

const char *const dom_activities[5] = {"beach", "city", "nature", "food", "culture"};
const char *const dom_trip_fields[8] = {"id", "dest", "year", "days", "cost", "rating", "activity", "photos"};

static bool is_activity(const char *value) {
    int i;
    for (i = 0; i < 5; i++) if (strcmp(dom_activities[i], value) == 0) return true;
    return false;
}

static bool field_allowed(const char *key, int first) {
    int i;
    for (i = first; i < 8; i++) if (strcmp(key, dom_trip_fields[i]) == 0) return true;
    return false;
}

static StatusCode fill_core(const Field *id_field, const Field *dest_field, const Field *year_field,
                            const Field *days_field, const Field *cost_field, const Field *rating_field,
                            const Field *activity_field, const Field *photos_field, Trip *trip) {
    StatusCode status;
    Trip value;
    memset(&value, 0, sizeof(value));
    status = (StatusCode)lex_parse_word(id_field->value, TRIP_ID_MAX, value.id);
    if (status != ST_OK) return status;
    status = (StatusCode)lex_parse_word(dest_field->value, TRIP_DEST_MAX, value.dest);
    if (status != ST_OK) return status;
    status = (StatusCode)lex_parse_int(year_field->value, 1900, 2100, &value.year);
    if (status != ST_OK) return status;
    status = (StatusCode)lex_parse_int(days_field->value, 1, 365, &value.days);
    if (status != ST_OK) return status;
    status = (StatusCode)lex_parse_int(cost_field->value, 0, 100000000, &value.cost);
    if (status != ST_OK) return status;
    status = (StatusCode)lex_parse_int(rating_field->value, 0, 10000, &value.rating);
    if (status != ST_OK) return status;
    if (!is_activity(activity_field->value)) return ST_BAD_ARG;
    snprintf(value.activity, sizeof(value.activity), "%s", activity_field->value);
    status = (StatusCode)lex_parse_int(photos_field->value, 0, 999, &value.photos);
    if (status != ST_OK) return status;
    *trip = value;
    return ST_OK;
}

StatusCode dom_build_trip(const Field *fields, int count, Trip *trip) {
    const Field *id = lex_find(fields, count, "id");
    const Field *dest = lex_find(fields, count, "dest");
    const Field *year = lex_find(fields, count, "year");
    const Field *days = lex_find(fields, count, "days");
    const Field *cost = lex_find(fields, count, "cost");
    const Field *rating = lex_find(fields, count, "rating");
    const Field *activity = lex_find(fields, count, "activity");
    const Field *photos = lex_find(fields, count, "photos");
    Field default_photos;
    int i;
    if (id == NULL || dest == NULL || year == NULL || days == NULL ||
        cost == NULL || rating == NULL || activity == NULL) return ST_MISSING_ARG;
    for (i = 0; i < count; i++) {
        if (!field_allowed(fields[i].key, 0)) return ST_BAD_ARG;
    }
    if (photos == NULL) {
        memset(&default_photos, 0, sizeof(default_photos));
        snprintf(default_photos.value, sizeof(default_photos.value), "0");
        photos = &default_photos;
    }
    return fill_core(id, dest, year, days, cost, rating, activity, photos, trip);
}

StatusCode dom_apply_changes(const Trip *trip, const Field *fields, int count, Trip *updated) {
    Trip value = *trip;
    int i;
    if (count == 0) return ST_MISSING_ARG;
    for (i = 0; i < count; i++) {
        const Field *field = &fields[i];
        StatusCode status = ST_OK;
        if (!field_allowed(field->key, 1)) return ST_BAD_ARG;
        if (strcmp(field->key, "dest") == 0) {
            status = (StatusCode)lex_parse_word(field->value, TRIP_DEST_MAX, value.dest);
        } else if (strcmp(field->key, "year") == 0) {
            status = (StatusCode)lex_parse_int(field->value, 1900, 2100, &value.year);
        } else if (strcmp(field->key, "days") == 0) {
            status = (StatusCode)lex_parse_int(field->value, 1, 365, &value.days);
        } else if (strcmp(field->key, "cost") == 0) {
            status = (StatusCode)lex_parse_int(field->value, 0, 100000000, &value.cost);
        } else if (strcmp(field->key, "rating") == 0) {
            status = (StatusCode)lex_parse_int(field->value, 0, 10000, &value.rating);
        } else if (strcmp(field->key, "activity") == 0) {
            if (!is_activity(field->value)) status = ST_BAD_ARG;
            else snprintf(value.activity, sizeof(value.activity), "%s", field->value);
        } else if (strcmp(field->key, "photos") == 0) {
            status = (StatusCode)lex_parse_int(field->value, 0, 999, &value.photos);
        }
        if (status != ST_OK) return status;
    }
    *updated = value;
    return ST_OK;
}

const char *dom_status(const Trip *trip) {
    return trip->year < 2026 ? "past" : "future";
}
