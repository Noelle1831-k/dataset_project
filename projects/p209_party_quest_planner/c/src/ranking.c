#include "app.h"

EvalInfo eval_quest(const State *st, const Quest *quest) {
    EvalInfo info;
    info.need = quest->diff * 100;
    info.power = team_power(st, quest);
    info.roles = role_coverage(st, quest);
    long ratio = 0;
    if (info.need > 0) {
        ratio = (long)info.power * 6000 / info.need;
    }
    if (ratio > 6000) {
        ratio = 6000;
    }
    long score = ratio + info.roles * 1000;
    if (score > 10000) {
        score = 10000;
    }
    info.score = (int)score;
    info.hint = "WEAK";
    if (info.score >= 8000) {
        info.hint = "READY";
    } else if (info.score >= 5000) {
        info.hint = "RISKY";
    }
    return info;
}

void cmd_eval(State *st, History *hist, char *tok[], int n) {
    long qid_value = 0;
    (void)hist;
    if (n != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tok[1], &qid_value)) {
        printf("ERR ARG\n");
        return;
    }
    int qid = (int)qid_value;
    Quest *quest = quest_find(st, qid);
    if (quest == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    EvalInfo info = eval_quest(st, quest);
    printf("EVAL %d SCORE %d POWER %d ROLES %d NEED %d STATUS %s\n", qid,
           info.score, info.power, info.roles, info.need, info.hint);
}

typedef struct {
    int qid;
    int score;
    int deadline;
    const char *hint;
} RankRow;

static int rank_cmp(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->deadline != b->deadline) {
        return a->deadline - b->deadline;
    }
    if (a->qid < b->qid) {
        return -1;
    }
    if (a->qid > b->qid) {
        return 1;
    }
    return 0;
}

void cmd_rank(State *st, History *hist, char *tok[], int n) {
    long limit_value = 0;
    (void)hist;
    if (n != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tok[1], &limit_value)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(limit_value, 1, MAX_QUESTS)) {
        printf("ERR RANGE\n");
        return;
    }
    int limit = (int)limit_value;
    RankRow rows[MAX_QUESTS];
    int count = 0;
    int i = 0;
    while (i < st->nq) {
        Quest *quest = &st->quests[i];
        if (quest->status == STATUS_OPEN) {
            EvalInfo info = eval_quest(st, quest);
            rows[count].qid = quest->id;
            rows[count].score = info.score;
            rows[count].deadline = quest->deadline;
            rows[count].hint = info.hint;
            count += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), rank_cmp);
    int shown = 0;
    while (shown < count && shown < limit) {
        printf("RANK %d %d %d %s\n", shown + 1, rows[shown].qid, rows[shown].score,
               rows[shown].hint);
        shown += 1;
    }
    printf("OK %d\n", shown);
}
