#include "app.h"

void athlete_summary(Store *store, const Athlete *athlete, Summary *row) {
    long long total = 0;
    int goals = 0;
    int records = 0;
    copy_text(row->ath_id, sizeof(row->ath_id), athlete->ath_id);
    copy_text(row->name, sizeof(row->name), athlete->name);
    for (int idx = 0; idx < store->order_count; idx += 1) {
        Record *record = store_find_record(store, store->order[idx]);
        if (record == NULL) {
            continue;
        }
        if (strcmp(record->ath_id, athlete->ath_id) != 0) {
            continue;
        }
        total += score_of(record->goals, record->assists, record->minutes, record->shots);
        goals += record->goals;
        records += 1;
    }
    row->total = total;
    row->goals = goals;
    row->records = records;
}

int query_candidates(Store *store, long long min_total, Summary *rows, int max_rows) {
    int count = 0;
    for (int idx = 0; idx < store->athlete_count; idx += 1) {
        Athlete *athlete = &store->athletes[idx];
        if (strcmp(athlete->sport, store->sport) != 0) {
            continue;
        }
        Summary row;
        athlete_summary(store, athlete, &row);
        if (row.total < min_total) {
            continue;
        }
        if (count >= max_rows) {
            break;
        }
        rows[count] = row;
        count += 1;
    }
    return count;
}

int query_records(Store *store, Record *records, int max_records) {
    int count = 0;
    for (int idx = 0; idx < store->order_count; idx += 1) {
        Record *record = store_find_record(store, store->order[idx]);
        if (record == NULL) {
            continue;
        }
        Athlete *owner = store_find_athlete(store, record->ath_id);
        if (owner == NULL) {
            continue;
        }
        if (strcmp(owner->sport, store->sport) != 0) {
            continue;
        }
        if (count >= max_records) {
            break;
        }
        records[count] = *record;
        count += 1;
    }
    return count;
}
