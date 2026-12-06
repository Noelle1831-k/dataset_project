#include "app.h"

void state_lines(const Match *match, int undo_depth, Result *result) {
    char line[MAX_LINE];
    snprintf(line, MAX_LINE,
             "STATE sport=%s home=%s away=%s score=%d-%d players=%d plays=%d fouls=%d ejected=%d undo=%d",
             sport_name(match), match->teams[0], match->teams[1],
             match->score[0], match->score[1], match->player_count,
             match->plays, match->fouls, count_ejected(match), undo_depth);
    result_add(result, line);
}

void team_lines(const Match *match, const char *name, Result *result) {
    int team = team_index(match, name);
    if (team < 0) {
        result_add(result, "ERR TEAM");
        return;
    }
    Player roster[MAX_PLAYERS];
    int count = 0;
    for (int i = 0; i < match->player_count; i++) {
        if (match->players[i].team == team) {
            roster[count] = match->players[i];
            count++;
        }
    }
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(roster[j].name, roster[i].name) < 0) {
                Player temp = roster[i];
                roster[i] = roster[j];
                roster[j] = temp;
            }
        }
    }
    char line[MAX_LINE];
    snprintf(line, MAX_LINE, "TEAM %s score=%d players=%d",
             name, match->score[team], count);
    result_add(result, line);
    for (int i = 0; i < count; i++) {
        snprintf(line, MAX_LINE, "P %s pts=%d fouls=%d yellow=%d ejected=%d",
                 roster[i].name, roster[i].pts, roster[i].fouls,
                 roster[i].yellow, roster[i].ejected ? 1 : 0);
        result_add(result, line);
    }
    result_add(result, "END");
}
