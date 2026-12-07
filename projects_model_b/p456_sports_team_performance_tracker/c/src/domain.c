#include "common.h"

static void copy_text(char *target, size_t cap, const char *source) {
    if (cap == 0) {
        return;
    }
    snprintf(target, cap, "%s", source);
}

void dom_make_team(Team *team, const char *name, const char *league) {
    memset(team, 0, sizeof(*team));
    copy_text(team->name, sizeof(team->name), name);
    copy_text(team->league, sizeof(team->league), league);
    copy_text(team->last, sizeof(team->last), "NONE");
}

bool dom_valid_result(const char *result) {
    return strcmp(result, "W") == 0 || strcmp(result, "D") == 0 ||
           strcmp(result, "L") == 0;
}

void dom_apply_match(Team *team, int64_t goals, int64_t assists, int64_t shots,
                     int64_t possession, const char *result, char *old_last, size_t cap) {
    copy_text(old_last, cap, team->last);
    team->matches += 1;
    team->goals += goals;
    team->assists += assists;
    team->shots += shots;
    team->possession_sum += possession;
    if (strcmp(result, "W") == 0) {
        team->wins += 1;
        team->points += 3;
    } else if (strcmp(result, "D") == 0) {
        team->draws += 1;
        team->points += 1;
    } else {
        team->losses += 1;
    }
    copy_text(team->last, sizeof(team->last), result);
}

void dom_undo_match(Team *team, int64_t goals, int64_t assists, int64_t shots,
                    int64_t possession, const char *result, const char *old_last) {
    team->matches -= 1;
    team->goals -= goals;
    team->assists -= assists;
    team->shots -= shots;
    team->possession_sum -= possession;
    if (strcmp(result, "W") == 0) {
        team->wins -= 1;
        team->points -= 3;
    } else if (strcmp(result, "D") == 0) {
        team->draws -= 1;
        team->points -= 1;
    } else {
        team->losses -= 1;
    }
    copy_text(team->last, sizeof(team->last), old_last);
}

bool dom_valid_metric(const char *metric) {
    return strcmp(metric, "points") == 0 || strcmp(metric, "goals") == 0 ||
           strcmp(metric, "assists") == 0 || strcmp(metric, "shots") == 0 ||
           strcmp(metric, "matches") == 0 || strcmp(metric, "poss_avg") == 0 ||
           strcmp(metric, "acc_bp") == 0;
}

bool dom_metric_value(const Team *team, const char *metric, int64_t *value) {
    if (strcmp(metric, "points") == 0) {
        *value = team->points;
    } else if (strcmp(metric, "goals") == 0) {
        *value = team->goals;
    } else if (strcmp(metric, "assists") == 0) {
        *value = team->assists;
    } else if (strcmp(metric, "shots") == 0) {
        *value = team->shots;
    } else if (strcmp(metric, "matches") == 0) {
        *value = team->matches;
    } else if (strcmp(metric, "poss_avg") == 0) {
        *value = team->matches == 0 ? 0 : team->possession_sum / team->matches;
    } else if (strcmp(metric, "acc_bp") == 0) {
        *value = team->shots == 0 ? 0 : team->goals * 10000 / team->shots;
    } else {
        return false;
    }
    return true;
}
