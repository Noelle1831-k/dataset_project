#include "app.h"

int calculate_score(int tier, int enemy, int skill, int time) {
    int base = tier * 40;
    int power = enemy * 3;
    int craft = skill * 2;
    int urgency = 300 - time;
    return base + power + craft + urgency;
}

const char *grade_for(int score) {
    if (score < 1000) {
        return "Easy";
    }
    if (score < 1800) {
        return "Normal";
    }
    if (score < 2600) {
        return "Hard";
    }
    return "Epic";
}

int quest_score(const Quest *quest) {
    return calculate_score(quest->tier, quest->enemy, quest->skill, quest->time);
}

static int compare_rank(const void *left, const void *right) {
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    int left_score = quest_score(a);
    int right_score = quest_score(b);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    return strcmp(a->qid, b->qid);
}

void rank_quests(Store *store, int limit, Out *out) {
    Quest ranked[MAX_QUESTS];
    int i = 0;
    while (i < store->count) {
        ranked[i] = store->quests[i];
        i += 1;
    }
    qsort(ranked, (size_t)store->count, sizeof(Quest), compare_rank);
    int shown = limit;
    if (shown > store->count) {
        shown = store->count;
    }
    out_append(out, "OK TOP %d", shown);
    i = 0;
    while (i < shown) {
        int score = quest_score(&ranked[i]);
        out_append(out, "\nRANK %d %s %d %s", i + 1, ranked[i].qid, score,
                   grade_for(score));
        i += 1;
    }
}
