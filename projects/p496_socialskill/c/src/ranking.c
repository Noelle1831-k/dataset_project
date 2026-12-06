#include "app.h"

int collect_candidates(const State *st, int skill, Candidate *out, int cap) {
    int count = 0;
    for (int i = 0; i < st->user_count; i++) {
        const User *user = &st->users[i];
        const SkillSlot *slot = &user->skills[skill];
        if (slot->attempts == 0) {
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count].user = user;
        out[count].skill = skill;
        count += 1;
    }
    return count;
}

static int compare_candidates(const void *pa, const void *pb) {
    const Candidate *a = (const Candidate *)pa;
    const Candidate *b = (const Candidate *)pb;
    const SkillSlot *sa = &a->user->skills[a->skill];
    const SkillSlot *sb = &b->user->skills[b->skill];
    if (sa->points != sb->points) {
        return sa->points > sb->points ? -1 : 1;
    }
    if (sa->attempts != sb->attempts) {
        return sa->attempts < sb->attempts ? -1 : 1;
    }
    return strcmp(a->user->uid, b->user->uid);
}

void rank_command(const State *st, int argc, char **argv) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int skill = skill_index(argv[0]);
    if (skill < 0) {
        printf("ERR SKILL\n");
        return;
    }
    long long limit = 0;
    if (!parse_int(argv[1], &limit) || !in_range(limit, 1, 100)) {
        printf("ERR K\n");
        return;
    }
    Candidate candidates[MAX_USERS];
    int count = collect_candidates(st, skill, candidates, MAX_USERS);
    if (count == 0) {
        printf("RANK EMPTY\n");
        return;
    }
    qsort(candidates, (size_t)count, sizeof(Candidate), compare_candidates);
    int pos = 1;
    for (int i = 0; i < count; i++) {
        if (pos > (int)limit) {
            break;
        }
        const SkillSlot *slot = &candidates[i].user->skills[skill];
        printf("RANK %d %s points=%d attempts=%d avg=%lld\n", pos,
               candidates[i].user->uid, slot->points, slot->attempts,
               avg_of(slot->score_sum, slot->attempts));
        pos += 1;
    }
}
