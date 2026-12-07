#include "app.h"

static const int LIMITS[4][2] = {{0, 99}, {0, 99}, {0, 999}, {0, 99}};

static const char *read_metrics(char *tokens[], int start, int values[4]) {
    for (int idx = 0; idx < 4; idx += 1) {
        long long parsed = 0;
        if (!parse_integer(tokens[start + idx], &parsed)) {
            return "ERR BAD_ARG";
        }
        if (parsed < LIMITS[idx][0] || parsed > LIMITS[idx][1]) {
            return "ERR RANGE";
        }
        values[idx] = (int)parsed;
    }
    if (values[0] > values[3]) {
        return "ERR RANGE";
    }
    return NULL;
}

void init_session(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    long long capacity = 0;
    if (!is_word(tokens[1], MAX_SPORT)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!parse_integer(tokens[2], &capacity)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (capacity < 1 || capacity > 50000) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    store_reset(store, tokens[1], (int)capacity);
    snprintf(out, cap, "OK INIT %s %d", tokens[1], (int)capacity);
}

void add_athlete(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    if (!is_word(tokens[1], MAX_WORD) || !is_word(tokens[2], MAX_WORD)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (store_find_athlete(store, tokens[1]) != NULL) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    if (store_roster_size(store) >= store->capacity) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    Athlete *athlete = &store->athletes[store->athlete_count];
    copy_text(athlete->ath_id, sizeof(athlete->ath_id), tokens[1]);
    copy_text(athlete->name, sizeof(athlete->name), tokens[2]);
    copy_text(athlete->sport, sizeof(athlete->sport), store->sport);
    store->athlete_count += 1;
    UndoAction action;
    memset(&action, 0, sizeof(action));
    copy_text(action.kind, sizeof(action.kind), "ADD");
    copy_text(action.ath_id, sizeof(action.ath_id), tokens[1]);
    history_push(store, &action);
    snprintf(out, cap, "OK ADD %s %s %s", tokens[1], tokens[2], store->sport);
}

void add_record(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 7) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int rid = 0;
    if (!parse_id(tokens[1], &rid)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!is_word(tokens[2], MAX_WORD)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    int values[4] = {0, 0, 0, 0};
    const char *error = read_metrics(tokens, 3, values);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    if (store_find_record(store, rid) != NULL) {
        snprintf(out, cap, "ERR DUP_RID");
        return;
    }
    if (store_find_athlete(store, tokens[2]) == NULL) {
        snprintf(out, cap, "ERR NO_ATHLETE");
        return;
    }
    if (store_record_size(store) >= store->capacity) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    Record record;
    record.rid = rid;
    copy_text(record.ath_id, sizeof(record.ath_id), tokens[2]);
    record.goals = values[0];
    record.assists = values[1];
    record.minutes = values[2];
    record.shots = values[3];
    store_attach_record(store, &record);
    UndoAction action;
    memset(&action, 0, sizeof(action));
    copy_text(action.kind, sizeof(action.kind), "RECORD");
    action.rid = rid;
    history_push(store, &action);
    snprintf(out, cap, "OK RECORD %d", rid);
}

void edit_record(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 6) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int rid = 0;
    if (!parse_id(tokens[1], &rid)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    int values[4] = {0, 0, 0, 0};
    const char *error = read_metrics(tokens, 2, values);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    Record *record = store_find_record(store, rid);
    if (record == NULL) {
        snprintf(out, cap, "ERR NO_RECORD");
        return;
    }
    UndoAction action;
    memset(&action, 0, sizeof(action));
    copy_text(action.kind, sizeof(action.kind), "EDIT");
    action.rid = rid;
    action.prev_goals = record->goals;
    action.prev_assists = record->assists;
    action.prev_minutes = record->minutes;
    action.prev_shots = record->shots;
    history_push(store, &action);
    record->goals = values[0];
    record->assists = values[1];
    record->minutes = values[2];
    record->shots = values[3];
    snprintf(out, cap, "OK EDIT %d", rid);
}

void delete_record(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 2) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int rid = 0;
    if (!parse_id(tokens[1], &rid)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    Record *record = store_find_record(store, rid);
    if (record == NULL) {
        snprintf(out, cap, "ERR NO_RECORD");
        return;
    }
    UndoAction action;
    memset(&action, 0, sizeof(action));
    copy_text(action.kind, sizeof(action.kind), "DEL");
    action.rid = rid;
    action.snap = *record;
    store_detach_record(store, rid);
    history_push(store, &action);
    snprintf(out, cap, "OK DEL %d", rid);
}
