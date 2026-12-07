#include "common.h"

bool dom_valid_sport(const char *sport) {
    return sport != NULL
        && (strcmp(sport, "running") == 0 || strcmp(sport, "cycling") == 0
            || strcmp(sport, "swimming") == 0 || strcmp(sport, "lifting") == 0);
}

StatusCode dom_make_athlete(Athlete *athlete, const char *athlete_id, const char *sport) {
    if (athlete == NULL || athlete_id == NULL || !dom_valid_sport(sport)) {
        return ST_BAD_SPORT;
    }
    memset(athlete, 0, sizeof(*athlete));
    snprintf(athlete->athlete_id, sizeof(athlete->athlete_id), "%s", athlete_id);
    snprintf(athlete->sport, sizeof(athlete->sport), "%s", sport);
    athlete->record_count = 0;
    return ST_OK;
}

StatusCode dom_make_performance(Performance *record, const char *game,
                                int64_t score, int64_t minutes, int64_t seq) {
    if (record == NULL || game == NULL || score < 0 || score > 1000
        || minutes < 1 || minutes > 600) {
        return ST_BAD_ARG;
    }
    memset(record, 0, sizeof(*record));
    snprintf(record->game, sizeof(record->game), "%s", game);
    record->score = score;
    record->minutes = minutes;
    record->seq = seq;
    return ST_OK;
}
