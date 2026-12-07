#include "app.h"

static void copy_text(char *dest, size_t cap, const char *src) {
    snprintf(dest, cap, "%s", src);
}

static void insert_member(State *st, const Member *member) {
    int pos = st->nm;
    while (pos > 0 && st->members[pos - 1].id > member->id) {
        st->members[pos] = st->members[pos - 1];
        pos -= 1;
    }
    st->members[pos] = *member;
    st->nm += 1;
}

static void insert_quest(State *st, const Quest *quest) {
    int pos = st->nq;
    while (pos > 0 && st->quests[pos - 1].id > quest->id) {
        st->quests[pos] = st->quests[pos - 1];
        pos -= 1;
    }
    st->quests[pos] = *quest;
    st->nq += 1;
}

void cmd_member(State *st, History *hist, char *tok[], int n) {
    long mid_value = 0;
    long power_value = 0;
    if (n != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tok[1], &mid_value) || !parse_int(tok[4], &power_value)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(mid_value, 1, MAX_ID)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(power_value, 1, MAX_POWER)) {
        printf("ERR RANGE\n");
        return;
    }
    int role = role_index(tok[3]);
    if (!valid_name(tok[2]) || role < 0) {
        printf("ERR ARG\n");
        return;
    }
    int mid = (int)mid_value;
    if (member_find(st, mid) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (st->nm >= MAX_MEMBERS) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_push(hist, st);
    Member member;
    member.id = mid;
    copy_text(member.name, NAME_CAP, tok[2]);
    copy_text(member.role, sizeof(member.role), role_name(role));
    member.power = (int)power_value;
    member.quest = 0;
    insert_member(st, &member);
    printf("OK MEMBER %d\n", mid);
}

void cmd_quest(State *st, History *hist, char *tok[], int n) {
    long qid_value = 0;
    long diff_value = 0;
    long deadline_value = 0;
    if (n != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tok[1], &qid_value) || !parse_int(tok[3], &diff_value) ||
        !parse_int(tok[4], &deadline_value)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(qid_value, 1, MAX_ID)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(diff_value, 1, MAX_DIFFICULTY)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(deadline_value, 1, MAX_DEADLINE)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!valid_name(tok[2]) || !valid_tag(tok[5])) {
        printf("ERR ARG\n");
        return;
    }
    int qid = (int)qid_value;
    if (quest_find(st, qid) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (st->nq >= MAX_QUESTS) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_push(hist, st);
    Quest quest;
    quest.id = qid;
    copy_text(quest.name, NAME_CAP, tok[2]);
    quest.diff = (int)diff_value;
    quest.deadline = (int)deadline_value;
    copy_text(quest.tag, TAG_CAP, tok[5]);
    quest.status = STATUS_OPEN;
    quest.work = 0;
    quest.team_n = 0;
    quest.warned = 0;
    quest.done_tick = 0;
    insert_quest(st, &quest);
    printf("OK QUEST %d\n", qid);
}

void cmd_assign(State *st, History *hist, char *tok[], int n) {
    long qid_value = 0;
    long mid_value = 0;
    if (n != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tok[1], &qid_value) || !parse_int(tok[2], &mid_value)) {
        printf("ERR ARG\n");
        return;
    }
    int qid = (int)qid_value;
    int mid = (int)mid_value;
    Quest *quest = quest_find(st, qid);
    Member *member = member_find(st, mid);
    if (quest == NULL || member == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (quest->status != STATUS_OPEN) {
        printf("ERR STATE\n");
        return;
    }
    if (member->quest == qid) {
        printf("ERR EXISTS\n");
        return;
    }
    if (member->quest != 0) {
        printf("ERR CONFLICT\n");
        return;
    }
    if (quest->team_n >= MAX_TEAM) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_push(hist, st);
    quest->team[quest->team_n] = mid;
    quest->team_n += 1;
    member->quest = qid;
    printf("OK ASSIGN %d %d %d\n", qid, mid, quest->team_n);
}

void cmd_tick(State *st, History *hist, char *tok[], int n) {
    long ticks_value = 0;
    if (n != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tok[1], &ticks_value)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(ticks_value, 1, MAX_TICKS)) {
        printf("ERR RANGE\n");
        return;
    }
    int ticks = (int)ticks_value;
    history_push(hist, st);
    int completed = 0;
    int overdue = 0;
    int step = 0;
    while (step < ticks) {
        st->tick += 1;
        int i = 0;
        while (i < st->nq) {
            Quest *quest = &st->quests[i];
            if (quest->status != STATUS_OPEN) {
                i += 1;
                continue;
            }
            int power = team_power(st, quest);
            if (power > 0) {
                quest->work += power;
            }
            if (quest->work >= quest->diff * 200) {
                quest->status = STATUS_DONE;
                quest->done_tick = st->tick;
                release_team(st, quest);
                completed += 1;
                i += 1;
                continue;
            }
            if (st->tick > quest->deadline) {
                quest->status = STATUS_OVERDUE;
                release_team(st, quest);
                overdue += 1;
                i += 1;
                continue;
            }
            if (!quest->warned && quest->deadline - st->tick <= 3) {
                quest->warned = 1;
                st->alerts += 1;
            }
            i += 1;
        }
        step += 1;
    }
    printf("TICK %d NOW %d DONE %d OVERDUE %d ALERTS %d\n", ticks, st->tick,
           completed, overdue, st->alerts);
}
