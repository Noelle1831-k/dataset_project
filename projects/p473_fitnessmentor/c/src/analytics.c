#include "app.h"

static int MuscleOrder[5] = {4, 3, 2, 1, 0};

void MemberReport(const Store *st, const Member *member) {
    int sessions = 0;
    int minutes = 0;
    int load = 0;
    int rpe_sum = 0;
    int tally[5] = {0, 0, 0, 0, 0};
    int unique = 0;
    int avg_centi = 0;
    int best_muscle = -1;
    int best_count = 0;
    for (int i = 0; i < st->session_count; i += 1) {
        int muscle = -1;
        if (strcmp(st->sessions[i].member, member->id) != 0) {
            continue;
        }
        sessions += 1;
        minutes += st->sessions[i].minutes;
        load += st->sessions[i].minutes * st->sessions[i].rpe;
        rpe_sum += st->sessions[i].rpe;
        muscle = MuscleOf(st, st->sessions[i].exercise);
        if (muscle < 0) {
            continue;
        }
        tally[muscle] += 1;
    }
    if (sessions > 0) {
        avg_centi = (rpe_sum * 100) / sessions;
    }
    unique = DistinctExercises(st, member->id);
    for (int k = 0; k < 5; k += 1) {
        int muscle = MuscleOrder[k];
        if (tally[muscle] > best_count) {
            best_muscle = muscle;
            best_count = tally[muscle];
        }
    }
    printf("STATS %s SESSIONS %d\n", member->id, sessions);
    printf("STATS %s MINUTES %d\n", member->id, minutes);
    printf("STATS %s LOAD %d\n", member->id, load);
    printf("STATS %s AVG_RPE_CENTI %d\n", member->id, avg_centi);
    printf("STATS %s UNIQUE %d\n", member->id, unique);
    if (best_muscle < 0) {
        printf("STATS %s TOP NONE %d\n", member->id, best_count);
    } else {
        printf("STATS %s TOP %s %d\n", member->id, MUSCLES[best_muscle], best_count);
    }
}

void GlobalReport(const Store *st) {
    int minutes = 0;
    for (int i = 0; i < st->session_count; i += 1) {
        minutes += st->sessions[i].minutes;
    }
    printf("STATS * EXERCISES %d\n", ExerciseCount(st));
    printf("STATS * MEMBERS %d\n", MemberCount(st));
    printf("STATS * SESSIONS %d\n", st->session_count);
    printf("STATS * MINUTES %d\n", minutes);
}

void CmdStats(Store *st, Tokens *toks) {
    Member *member = NULL;
    if (toks->count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (strcmp(toks->item[1], "*") == 0) {
        GlobalReport(st);
        return;
    }
    if (!IsToken(toks->item[1], ID_LIMIT)) {
        printf("ERR BAD_ID\n");
        return;
    }
    member = FindMember(st, toks->item[1]);
    if (member == NULL) {
        printf("ERR NO_MEMBER\n");
        return;
    }
    MemberReport(st, member);
}
