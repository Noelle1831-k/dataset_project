#include "common.h"

Team *reg_team(Registry *registry, const char *id) {
    for (int index = 0; index < registry->team_count; ++index) {
        if (strcmp(registry->teams[index].id, id) == 0) {
            return &registry->teams[index];
        }
    }
    return NULL;
}

Athlete *reg_athlete(Registry *registry, const char *id) {
    for (int index = 0; index < registry->athlete_count; ++index) {
        if (strcmp(registry->athletes[index].id, id) == 0) {
            return &registry->athletes[index];
        }
    }
    return NULL;
}

StatusCode reg_add_team(Registry *registry, const Team *team) {
    if (registry->team_count >= TB_MAX_TEAMS) {
        return ST_EMPTY;
    }
    registry->teams[registry->team_count] = *team;
    registry->team_count += 1;
    return ST_OK;
}

StatusCode reg_add_athlete(Registry *registry, const Athlete *athlete) {
    if (registry->athlete_count >= TB_MAX_ATHLETES) {
        return ST_EMPTY;
    }
    Team *team = reg_team(registry, athlete->team);
    if (team == NULL || team->roster_count >= TB_MAX_ROSTER) {
        return ST_EMPTY;
    }
    registry->athletes[registry->athlete_count] = *athlete;
    registry->athlete_count += 1;
    strncpy(team->roster[team->roster_count], athlete->id, TB_MAX_ID);
    team->roster_count += 1;
    return ST_OK;
}

int reg_roster(Registry *registry, const Team *team, Athlete *out, int capacity) {
    int count = 0;
    for (int index = 0; index < team->roster_count && count < capacity; ++index) {
        Athlete *athlete = reg_athlete(registry, team->roster[index]);
        if (athlete != NULL) {
            out[count] = *athlete;
            count += 1;
        }
    }
    return count;
}

static int reg_team_pointer_compare(const void *left, const void *right) {
    const Team *a = *(Team *const *)left;
    const Team *b = *(Team *const *)right;
    return strcmp(a->id, b->id);
}

static int reg_athlete_pointer_compare(const void *left, const void *right) {
    const Athlete *a = *(Athlete *const *)left;
    const Athlete *b = *(Athlete *const *)right;
    return strcmp(a->id, b->id);
}

int reg_collect_teams(Registry *registry, Team *out[], int capacity) {
    int count = 0;
    for (int index = 0; index < registry->team_count && count < capacity; ++index) {
        out[count] = &registry->teams[index];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Team *), reg_team_pointer_compare);
    return count;
}

int reg_collect_athletes(Registry *registry, Athlete *out[], int capacity) {
    int count = 0;
    for (int index = 0; index < registry->athlete_count && count < capacity; ++index) {
        out[count] = &registry->athletes[index];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Athlete *), reg_athlete_pointer_compare);
    return count;
}
