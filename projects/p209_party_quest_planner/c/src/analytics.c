#include "app.h"

static int count_assigned(const State *st) {
    int assigned = 0;
    int i = 0;
    while (i < st->nm) {
        if (st->members[i].quest != 0) {
            assigned += 1;
        }
        i += 1;
    }
    return assigned;
}

static int count_status(const State *st, int status) {
    int total = 0;
    int i = 0;
    while (i < st->nq) {
        if (st->quests[i].status == status) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

void cmd_stats(State *st, History *hist, char *tok[], int n) {
    (void)hist;
    (void)tok;
    if (n != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int member_count = st->nm;
    int assigned = count_assigned(st);
    int quest_count = st->nq;
    int open_count = count_status(st, STATUS_OPEN);
    int done_count = count_status(st, STATUS_DONE);
    int overdue_count = count_status(st, STATUS_OVERDUE);
    int work_total = 0;
    int score_total = 0;
    int power_total = 0;
    int i = 0;
    while (i < st->nq) {
        work_total += st->quests[i].work;
        if (st->quests[i].status == STATUS_OPEN) {
            score_total += eval_quest(st, &st->quests[i]).score;
        }
        i += 1;
    }
    i = 0;
    while (i < st->nm) {
        power_total += st->members[i].power;
        i += 1;
    }
    int avg_score = 0;
    if (open_count > 0) {
        avg_score = score_total / open_count;
    }
    int avg_power = 0;
    if (member_count > 0) {
        avg_power = power_total / member_count;
    }
    printf("STATS MEMBERS %d ASSIGNED %d QUESTS %d OPEN %d DONE %d OVERDUE %d "
           "WORK %d ALERTS %d AVGSCORE %d AVGPOW %d\n",
           member_count, assigned, quest_count, open_count, done_count,
           overdue_count, work_total, st->alerts, avg_score, avg_power);
}
