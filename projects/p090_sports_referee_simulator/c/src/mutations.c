#include "app.h"

static const int PENALTY[3][3] = {{0, 1, 2}, {1, 2, 3}, {2, 4, 6}};
static const int SCORE_MAX[3] = {1, 3, 3};

void do_score(Match *match, const char *team_name, const char *player_name,
              const char *points_text, Result *result) {
    int team = team_index(match, team_name);
    if (team < 0) {
        result_add(result, "ERR TEAM");
        return;
    }
    if (!valid_name(player_name)) {
        result_add(result, "ERR PLAYER");
        return;
    }
    int points = 0;
    if (!parse_int_strict(points_text, 1, SCORE_MAX[match->sport], &points)) {
        result_add(result, "ERR POINTS");
        return;
    }
    int idx = find_player(match, player_name);
    if (idx >= 0 && match->players[idx].ejected) {
        result_add(result, "ERR EJECTED");
        return;
    }
    if (idx >= 0 && match->players[idx].team != team) {
        result_add(result, "ERR PLAYER");
        return;
    }
    if (match->plays >= MAX_PLAYS) {
        result_add(result, "ERR CAPACITY");
        return;
    }
    if (idx < 0) {
        if (match->player_count >= MAX_PLAYERS) {
            result_add(result, "ERR CAPACITY");
            return;
        }
        idx = add_player(match, player_name, team);
    }
    Player *player = &match->players[idx];
    player->pts += points;
    match->score[team] += points;
    match->play_log[match->plays] = points;
    match->plays++;
    char line[MAX_LINE];
    snprintf(line, MAX_LINE, "OK SCORE %s team=%s pts=%d score=%d-%d",
             player_name, match->teams[team], points, match->score[0], match->score[1]);
    result_add(result, line);
    strcpy(result->record.kind, "SCORE");
    strncpy(result->record.player, player_name, MAX_NAME);
    result->record.player[MAX_NAME] = '\0';
    result->record.team = team;
    result->record.points = points;
    result->record.ejected = 0;
    result->record.yellow_before = player->yellow;
    result->applied = 1;
}

void do_foul(Match *match, const char *team_name, const char *player_name,
             const char *severity_text, Result *result) {
    int team = team_index(match, team_name);
    if (team < 0) {
        result_add(result, "ERR TEAM");
        return;
    }
    if (!valid_name(player_name)) {
        result_add(result, "ERR PLAYER");
        return;
    }
    int severity = 0;
    if (!parse_int_strict(severity_text, 1, 3, &severity)) {
        result_add(result, "ERR SEVERITY");
        return;
    }
    int idx = find_player(match, player_name);
    if (idx >= 0 && match->players[idx].ejected) {
        result_add(result, "ERR EJECTED");
        return;
    }
    if (idx >= 0 && match->players[idx].team != team) {
        result_add(result, "ERR PLAYER");
        return;
    }
    if (match->fouls >= MAX_FOULS) {
        result_add(result, "ERR CAPACITY");
        return;
    }
    if (idx < 0) {
        if (match->player_count >= MAX_PLAYERS) {
            result_add(result, "ERR CAPACITY");
            return;
        }
        idx = add_player(match, player_name, team);
    }
    Player *player = &match->players[idx];
    int yellow_before = player->yellow;
    int penalty = PENALTY[match->sport][severity - 1];
    player->fouls++;
    int yellow = yellow_before;
    int ejected = 0;
    if (strcmp(sport_name(match), "SOCCER") == 0 && severity == 2) {
        yellow++;
        player->yellow = yellow;
        if (yellow >= 2) {
            ejected = 1;
        }
    } else if (severity == 3) {
        ejected = 1;
    }
    if (ejected) {
        player->ejected = 1;
    }
    int opponent = 1 - team;
    match->score[opponent] += penalty;
    match->fouls++;
    char line[MAX_LINE];
    snprintf(line, MAX_LINE, "OK FOUL %s team=%s sev=%d pen=%d score=%d-%d",
             player_name, match->teams[team], severity, penalty,
             match->score[0], match->score[1]);
    result_add(result, line);
    if (ejected) {
        snprintf(line, MAX_LINE, "EJECT %s", player_name);
        result_add(result, line);
    }
    strcpy(result->record.kind, "FOUL");
    strncpy(result->record.player, player_name, MAX_NAME);
    result->record.player[MAX_NAME] = '\0';
    result->record.team = team;
    result->record.points = penalty;
    result->record.ejected = ejected;
    result->record.yellow_before = yellow_before;
    result->applied = 1;
}
