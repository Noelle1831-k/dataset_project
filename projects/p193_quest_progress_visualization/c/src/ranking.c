#include "app.h"

int quest_rank_compare(const void *left, const void *right) {
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    int a_pct = quest_percent(a);
    int b_pct = quest_percent(b);
    if (a_pct != b_pct) {
        return a_pct > b_pct ? -1 : 1;
    }
    if (a->priority != b->priority) {
        return a->priority > b->priority ? -1 : 1;
    }
    if (a->qid < b->qid) {
        return -1;
    }
    if (a->qid > b->qid) {
        return 1;
    }
    return 0;
}

int ordered_quests(const State *state, Quest *out, int max_out) {
    int count = state->count;
    if (count > max_out) {
        count = max_out;
    }
    int index = 0;
    while (index < count) {
        out[index] = state->quests[index];
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Quest), quest_rank_compare);
    return count;
}

const Quest *best_quest(const State *state) {
    const Quest *best = NULL;
    int index = 0;
    while (index < state->count) {
        const Quest *quest = &state->quests[index];
        if (best == NULL || quest_rank_compare(quest, best) < 0) {
            best = quest;
        }
        index += 1;
    }
    return best;
}

int top_quests(const State *state, int limit, Quest *out, int max_out) {
    int count = ordered_quests(state, out, max_out);
    if (limit < count) {
        count = limit;
    }
    return count;
}

void format_rank_line(int place, const Quest *quest, char *output, size_t output_size) {
    snprintf(output, output_size, "R %d %d %d %d %s", place, quest->qid,
             quest_percent(quest), quest->priority, quest_status(quest));
}
