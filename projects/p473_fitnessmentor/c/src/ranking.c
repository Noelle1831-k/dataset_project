#include "app.h"

int Score(const Exercise *exercise, const Member *member) {
    int diff = exercise->intensity - member->level;
    int total = 0;
    int minutes = exercise->minutes;
    if (diff < 0) {
        diff = -diff;
    }
    total = 1000 + (300 - 60 * diff);
    if (minutes <= 30) {
        total += 150;
    } else if (minutes <= 60) {
        total += 75;
    } else {
        total += 25;
    }
    for (int j = 0; j < 3; j += 1) {
        int slot = -1;
        if (member->goal == 0) {
            slot = (j == 0) ? 0 : ((j == 1) ? 1 : 2);
        } else if (member->goal == 1) {
            slot = (j == 0) ? 4 : ((j == 1) ? 2 : 3);
        } else if (member->goal == 2) {
            slot = (j == 0) ? 4 : ((j == 1) ? 3 : 2);
        } else if (member->goal == 3) {
            slot = (j == 0) ? 3 : ((j == 1) ? 1 : 2);
        }
        if (slot >= 0 && exercise->muscle == slot) {
            total += 200;
            break;
        }
    }
    if (exercise->equip != 0) {
        total += 250;
    }
    return total;
}

static const Exercise *PickBest(const Exercise **pool, int pool_count, const Member *member,
                                const char chosen[][ID_LIMIT + 1], int chosen_count,
                                int remaining) {
    const Exercise *best = NULL;
    int best_score = -1;
    for (int i = 0; i < pool_count; i += 1) {
        int used = 0;
        int current = 0;
        for (int j = 0; j < chosen_count; j += 1) {
            if (strcmp(chosen[j], pool[i]->id) == 0) {
                used = 1;
                break;
            }
        }
        if (used) {
            continue;
        }
        if (pool[i]->minutes > remaining) {
            continue;
        }
        current = Score(pool[i], member);
        if (current > best_score) {
            best = pool[i];
            best_score = current;
        } else if (current == best_score && best != NULL) {
            if (strcmp(pool[i]->id, best->id) < 0) {
                best = pool[i];
            }
        }
    }
    return best;
}

int BuildPlan(const Store *st, const Member *member, const Exercise **chosen, int cap) {
    const Exercise *pool[MAX_EXERCISES];
    char chosen_ids[PLAN_LIMIT][ID_LIMIT + 1];
    int pool_count = CollectEligible(st, member, pool, MAX_EXERCISES);
    int remaining = member->budget;
    int count = 0;
    for (int m = 0; m < 5; m += 1) {
        const Exercise *best = NULL;
        int best_score = -1;
        if (count >= cap) {
            break;
        }
        for (int i = 0; i < pool_count; i += 1) {
            int used = 0;
            int current = 0;
            if (pool[i]->muscle != m) {
                continue;
            }
            for (int j = 0; j < count; j += 1) {
                if (strcmp(chosen_ids[j], pool[i]->id) == 0) {
                    used = 1;
                    break;
                }
            }
            if (used) {
                continue;
            }
            if (pool[i]->minutes > remaining) {
                continue;
            }
            current = Score(pool[i], member);
            if (current > best_score) {
                best = pool[i];
                best_score = current;
            } else if (current == best_score && best != NULL) {
                if (strcmp(pool[i]->id, best->id) < 0) {
                    best = pool[i];
                }
            }
        }
        if (best != NULL) {
            chosen[count] = best;
            CopyStr(chosen_ids[count], ID_LIMIT + 1, best->id);
            count += 1;
            remaining -= best->minutes;
        }
    }
    while (count < cap) {
        const Exercise *best = PickBest(pool, pool_count, member, chosen_ids, count, remaining);
        if (best == NULL) {
            break;
        }
        chosen[count] = best;
        CopyStr(chosen_ids[count], ID_LIMIT + 1, best->id);
        count += 1;
        remaining -= best->minutes;
    }
    return count;
}

void CmdPlan(Store *st, Tokens *toks) {
    Member *member = NULL;
    const Exercise *plan[PLAN_LIMIT];
    int count = 0;
    int total = 0;
    if (toks->count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (toks->item[1][0] == '\0' || (int)strlen(toks->item[1]) > ID_LIMIT) {
        printf("ERR BAD_ID\n");
        return;
    }
    member = FindMember(st, toks->item[1]);
    if (member == NULL) {
        printf("ERR NO_MEMBER\n");
        return;
    }
    if (!member->has_budget) {
        printf("ERR NO_BUDGET\n");
        return;
    }
    count = BuildPlan(st, member, plan, PLAN_LIMIT);
    if (count == 0) {
        printf("ERR NO_PLAN\n");
        return;
    }
    for (int i = 0; i < count; i += 1) {
        total += plan[i]->minutes;
    }
    printf("PLAN %s %d %d\n", toks->item[1], count, total);
    for (int i = 0; i < count; i += 1) {
        printf("EX %s %s %d\n", plan[i]->id, MUSCLES[plan[i]->muscle], plan[i]->minutes);
    }
}

static int ParseRankK(const char *token, int *out) {
    int length = (int)strlen(token);
    int value = 0;
    if (length == 0 || length > 4) {
        return 0;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
    }
    *out = value;
    return 1;
}

static void SortRanked(const Exercise **pool, int count, const Member *member) {
    for (int i = 0; i < count; i += 1) {
        for (int j = 0; j + 1 < count; j += 1) {
            const Exercise *left = pool[j];
            const Exercise *right = pool[j + 1];
            int a = Score(left, member);
            int b = Score(right, member);
            int swap = 0;
            if (a < b) {
                swap = 1;
            } else if (a == b && strcmp(left->id, right->id) > 0) {
                swap = 1;
            }
            if (swap) {
                pool[j] = right;
                pool[j + 1] = left;
            }
        }
    }
}

void CmdRank(Store *st, Tokens *toks) {
    Member *member = NULL;
    const Exercise *pool[MAX_EXERCISES];
    int count = 0;
    int k = 0;
    int shown = 0;
    if (toks->count != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (toks->item[1][0] == '\0' || (int)strlen(toks->item[1]) > ID_LIMIT) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!ParseRankK(toks->item[2], &k)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (k < 1 || k > 20) {
        printf("ERR RANGE\n");
        return;
    }
    member = FindMember(st, toks->item[1]);
    if (member == NULL) {
        printf("ERR NO_MEMBER\n");
        return;
    }
    count = CollectEligible(st, member, pool, MAX_EXERCISES);
    SortRanked(pool, count, member);
    shown = count;
    if (shown > k) {
        shown = k;
    }
    printf("RANK %s %d\n", toks->item[1], shown);
    for (int i = 0; i < shown; i += 1) {
        printf("%d %s %d\n", i + 1, pool[i]->id, Score(pool[i], member));
    }
}
