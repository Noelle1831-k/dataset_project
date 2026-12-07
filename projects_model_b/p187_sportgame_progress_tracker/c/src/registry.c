#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->next_seq = 1;
}

Athlete *reg_find(Registry *registry, const char *athlete_id) {
    for (int index = 0; index < registry->athlete_count; ++index) {
        if (strcmp(registry->athletes[index].athlete_id, athlete_id) == 0) {
            return &registry->athletes[index];
        }
    }
    return NULL;
}

Athlete *reg_lookup(Registry *registry, const char *athlete_id, StatusCode *status) {
    Athlete *athlete = reg_find(registry, athlete_id);
    if (status != NULL) {
        *status = athlete == NULL ? ST_NOT_FOUND : ST_OK;
    }
    return athlete;
}

StatusCode reg_register(Registry *registry, const char *athlete_id, const char *sport) {
    if (reg_find(registry, athlete_id) != NULL || registry->athlete_count >= MAX_ATHLETES) {
        return reg_find(registry, athlete_id) != NULL ? ST_EXISTS : ST_BAD_ARG;
    }
    Athlete athlete;
    StatusCode status = dom_make_athlete(&athlete, athlete_id, sport);
    if (status != ST_OK) {
        return status;
    }
    registry->athletes[registry->athlete_count] = athlete;
    registry->athlete_count += 1;
    return ST_OK;
}

StatusCode reg_log(Registry *registry, const char *athlete_id, const char *game,
                   int64_t score, int64_t minutes, Performance *out) {
    StatusCode status;
    Athlete *athlete = reg_lookup(registry, athlete_id, &status);
    if (athlete == NULL) {
        return status;
    }
    if (athlete->record_count >= MAX_RECORDS) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < athlete->record_count; ++index) {
        if (strcmp(athlete->records[index].game, game) == 0) {
            return ST_EXISTS;
        }
    }
    Performance record;
    status = dom_make_performance(&record, game, score, minutes, registry->next_seq);
    if (status != ST_OK) {
        return status;
    }
    registry->next_seq += 1;
    athlete->records[athlete->record_count] = record;
    athlete->record_count += 1;
    *out = record;
    return ST_OK;
}

StatusCode reg_update(Registry *registry, const char *athlete_id, const char *game,
                      int64_t score, int64_t minutes, Performance *out,
                      int64_t *old_score, int64_t *old_minutes) {
    StatusCode status;
    Athlete *athlete = reg_lookup(registry, athlete_id, &status);
    if (athlete == NULL) {
        return status;
    }
    for (int index = 0; index < athlete->record_count; ++index) {
        if (strcmp(athlete->records[index].game, game) == 0) {
            Performance fresh;
            status = dom_make_performance(&fresh, game, score, minutes,
                                          athlete->records[index].seq);
            if (status != ST_OK) {
                return status;
            }
            *old_score = athlete->records[index].score;
            *old_minutes = athlete->records[index].minutes;
            athlete->records[index] = fresh;
            *out = fresh;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *registry, const char *athlete_id, const char *game,
                      Performance *out) {
    StatusCode status;
    Athlete *athlete = reg_lookup(registry, athlete_id, &status);
    if (athlete == NULL) {
        return status;
    }
    for (int index = 0; index < athlete->record_count; ++index) {
        if (strcmp(athlete->records[index].game, game) == 0) {
            *out = athlete->records[index];
            for (int next = index; next + 1 < athlete->record_count; ++next) {
                athlete->records[next] = athlete->records[next + 1];
            }
            athlete->record_count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_drop_athlete(Registry *registry, const char *athlete_id) {
    for (int index = 0; index < registry->athlete_count; ++index) {
        if (strcmp(registry->athletes[index].athlete_id, athlete_id) == 0) {
            for (int next = index; next + 1 < registry->athlete_count; ++next) {
                registry->athletes[next] = registry->athletes[next + 1];
            }
            registry->athlete_count -= 1;
            return;
        }
    }
}

void reg_drop_game(Registry *registry, const char *athlete_id, const char *game) {
    Athlete *athlete = reg_find(registry, athlete_id);
    if (athlete == NULL) {
        return;
    }
    for (int index = 0; index < athlete->record_count; ++index) {
        if (strcmp(athlete->records[index].game, game) == 0) {
            for (int next = index; next + 1 < athlete->record_count; ++next) {
                athlete->records[next] = athlete->records[next + 1];
            }
            athlete->record_count -= 1;
            return;
        }
    }
}

StatusCode reg_restore_game(Registry *registry, const char *athlete_id, const Performance *record) {
    Athlete *athlete = reg_find(registry, athlete_id);
    if (athlete == NULL) {
        return ST_NOT_FOUND;
    }
    for (int index = 0; index < athlete->record_count; ++index) {
        if (strcmp(athlete->records[index].game, record->game) == 0) {
            athlete->records[index] = *record;
            return ST_OK;
        }
    }
    if (athlete->record_count >= MAX_RECORDS) {
        return ST_BAD_ARG;
    }
    athlete->records[athlete->record_count] = *record;
    athlete->record_count += 1;
    return ST_OK;
}

StatusCode reg_restore_values(Registry *registry, const char *athlete_id, const char *game,
                              int64_t score, int64_t minutes, int64_t seq) {
    Athlete *athlete = reg_find(registry, athlete_id);
    if (athlete == NULL) {
        return ST_NOT_FOUND;
    }
    for (int index = 0; index < athlete->record_count; ++index) {
        if (strcmp(athlete->records[index].game, game) == 0) {
            return dom_make_performance(&athlete->records[index], game, score, minutes, seq);
        }
    }
    return ST_NOT_FOUND;
}
