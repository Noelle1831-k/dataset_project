#include "common.h"

void reg_init(Registry *registry)
{
    registry->athlete_count = 0;
    registry->record_count = 0;
    registry->next_rec = 1;
}

void reg_add_athlete(Registry *registry, const Athlete *athlete)
{
    if (registry->athlete_count < REG_MAX_ATHLETES) {
        registry->athletes[registry->athlete_count] = *athlete;
        registry->athlete_count++;
    }
}

const Athlete *reg_get_athlete(const Registry *registry, const char *athlete_id)
{
    for (int index = 0; index < registry->athlete_count; index++) {
        if (strcmp(registry->athletes[index].athlete, athlete_id) == 0) {
            return &registry->athletes[index];
        }
    }
    return NULL;
}

i64 reg_next_record_id(Registry *registry)
{
    i64 rec = registry->next_rec;
    registry->next_rec++;
    return rec;
}

void reg_add_record(Registry *registry, const Record *record)
{
    if (registry->record_count < REG_MAX_RECORDS) {
        registry->records[registry->record_count] = *record;
        registry->record_count++;
    }
}

const Record *reg_get_record(const Registry *registry, i64 rec_id)
{
    for (int index = 0; index < registry->record_count; index++) {
        if (registry->records[index].rec == rec_id) {
            return &registry->records[index];
        }
    }
    return NULL;
}

bool reg_set_field(Registry *registry, i64 rec_id, const char *field, i64 value)
{
    for (int index = 0; index < registry->record_count; index++) {
        Record *record = &registry->records[index];
        if (record->rec != rec_id) {
            continue;
        }
        if (strcmp(field, "goals") == 0) {
            record->goals = value;
        } else if (strcmp(field, "assists") == 0) {
            record->assists = value;
        } else if (strcmp(field, "minutes") == 0) {
            record->minutes = value;
        } else if (strcmp(field, "rating") == 0) {
            record->rating = value;
        } else {
            return false;
        }
        return true;
    }
    return false;
}

bool reg_remove_record(Registry *registry, i64 rec_id)
{
    for (int index = 0; index < registry->record_count; index++) {
        if (registry->records[index].rec != rec_id) {
            continue;
        }
        for (int move = index; move + 1 < registry->record_count; move++) {
            registry->records[move] = registry->records[move + 1];
        }
        registry->record_count--;
        return true;
    }
    return false;
}

bool reg_match_exists(const Registry *registry, const char *athlete_id, const char *match)
{
    for (int index = 0; index < registry->record_count; index++) {
        const Record *record = &registry->records[index];
        if (strcmp(record->athlete, athlete_id) == 0 &&
            strcmp(record->match, match) == 0) {
            return true;
        }
    }
    return false;
}

Aggregate reg_aggregate(const Registry *registry, const char *athlete_id)
{
    Aggregate total;
    memset(&total, 0, sizeof(total));
    for (int index = 0; index < registry->record_count; index++) {
        const Record *record = &registry->records[index];
        if (strcmp(record->athlete, athlete_id) != 0) {
            continue;
        }
        total.games++;
        total.goals += record->goals;
        total.assists += record->assists;
        total.minutes += record->minutes;
        total.rating_sum += record->rating;
        total.score += record->goals * 100 + record->assists * 60 +
                       record->minutes + record->rating * 10;
    }
    if (total.games > 0) {
        total.rating = total.rating_sum / total.games;
    }
    return total;
}

void reg_restore(Registry *registry, const Snapshot *snapshot)
{
    if (snapshot->athlete_count > 0) {
        memcpy(registry->athletes, snapshot->athletes,
               sizeof(Athlete) * (size_t)snapshot->athlete_count);
    }
    if (snapshot->record_count > 0) {
        memcpy(registry->records, snapshot->records,
               sizeof(Record) * (size_t)snapshot->record_count);
    }
    registry->athlete_count = snapshot->athlete_count;
    registry->record_count = snapshot->record_count;
    registry->next_rec = snapshot->next_rec;
}
