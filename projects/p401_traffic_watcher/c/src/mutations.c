#include "app.h"

static int geometry_fields(char tokens[][TOKEN_LEN], int start, int *lanes,
                           int *length, int *speed, Result *error) {
    if (!parse_field(tokens[start], 1, 8, lanes, error)) {
        return 0;
    }
    if (!parse_field(tokens[start + 1], 10, 100000, length, error)) {
        return 0;
    }
    if (!parse_field(tokens[start + 2], 10, 160, speed, error)) {
        return 0;
    }
    return 1;
}

Result mutate_add(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count, Segment **added) {
    if (count != 6) {
        return ERR_SYNTAX;
    }
    const char *id = tokens[1];
    const char *name = tokens[2];
    if (!valid_id(id) || !valid_name(name)) {
        return ERR_SYNTAX;
    }
    int lanes = 0;
    int length = 0;
    int speed = 0;
    Result error = RES_OK;
    if (!geometry_fields(tokens, 3, &lanes, &length, &speed, &error)) {
        return error;
    }
    if (store_find(store, id) != NULL) {
        return ERR_DUP;
    }
    if (store_count(store) >= MAX_SEGMENTS) {
        return ERR_FULL;
    }
    Segment segment;
    segment_init(&segment, id, name, lanes, length, speed);
    segment_refresh(&segment);
    history_record(history, store, "ADD");
    *added = store_add(store, &segment);
    return RES_OK;
}

Result mutate_upd(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count, Segment **updated) {
    if (count != 5) {
        return ERR_SYNTAX;
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        return ERR_SYNTAX;
    }
    Segment *segment = store_find(store, id);
    if (segment == NULL) {
        return ERR_NOTFOUND;
    }
    int lanes = 0;
    int length = 0;
    int speed = 0;
    Result error = RES_OK;
    if (!geometry_fields(tokens, 2, &lanes, &length, &speed, &error)) {
        return error;
    }
    history_record(history, store, "UPD");
    segment->lanes = lanes;
    segment->length = length;
    segment->speed = speed;
    segment_refresh(segment);
    *updated = segment;
    return RES_OK;
}

Result mutate_del(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        return ERR_SYNTAX;
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        return ERR_SYNTAX;
    }
    if (store_find(store, id) == NULL) {
        return ERR_NOTFOUND;
    }
    history_record(history, store, "DEL");
    store_remove(store, id);
    return RES_OK;
}

Result mutate_obs(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count, Segment **updated) {
    if (count != 5) {
        return ERR_SYNTAX;
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        return ERR_SYNTAX;
    }
    Segment *segment = store_find(store, id);
    if (segment == NULL) {
        return ERR_NOTFOUND;
    }
    int volume = 0;
    int occupancy = 0;
    int incidents = 0;
    Result error = RES_OK;
    if (!parse_field(tokens[2], 0, 120000, &volume, &error)) {
        return error;
    }
    if (!parse_field(tokens[3], 0, 10000, &occupancy, &error)) {
        return error;
    }
    if (!parse_field(tokens[4], 0, 5, &incidents, &error)) {
        return error;
    }
    history_record(history, store, "OBS");
    segment->volume = volume;
    segment->occupancy = occupancy;
    segment->incidents = incidents;
    segment_refresh(segment);
    *updated = segment;
    return RES_OK;
}
