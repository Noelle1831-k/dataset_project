#include "app.h"

void format_quest(const Quest *quest, Out *out) {
    int score = quest_score(quest);
    out_append(out, "QUEST %s %d %d %d %d %d %s", quest->qid, quest->tier,
               quest->enemy, quest->skill, quest->time, score, grade_for(score));
}

int query_one(Store *store, const Tokens *tokens, Out *out, const char **error) {
    const char *qid = tokens->items[1];
    if (!valid_id(qid)) {
        *error = "ARG";
        return 0;
    }
    Quest *quest = store_get(store, qid);
    if (quest == NULL) {
        *error = "NOT_FOUND";
        return 0;
    }
    out_append(out, "OK ");
    format_quest(quest, out);
    *error = NULL;
    return 1;
}

static int compare_qid(const void *left, const void *right) {
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    return strcmp(a->qid, b->qid);
}

int list_quests(Store *store, const Tokens *tokens, Out *out, const char **error) {
    int tier = 0;
    int selected = 0;
    Quest matches[MAX_QUESTS];
    if (!parse_tier_spec(tokens->items[1], &tier, error)) {
        return 0;
    }
    int i = 0;
    while (i < store->count) {
        if (tier == 0 || store->quests[i].tier == tier) {
            matches[selected] = store->quests[i];
            selected += 1;
        }
        i += 1;
    }
    qsort(matches, (size_t)selected, sizeof(Quest), compare_qid);
    out_append(out, "OK LIST %d", selected);
    i = 0;
    while (i < selected) {
        out_append(out, "\n");
        format_quest(&matches[i], out);
        i += 1;
    }
    *error = NULL;
    return 1;
}
