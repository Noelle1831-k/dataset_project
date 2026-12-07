#include "app.h"

static void create_message(const char *action, const Quest *quest, Out *out) {
    int score = calculate_score(quest->tier, quest->enemy, quest->skill, quest->time);
    out_append(out, "OK %s %s %d %s", action, quest->qid, score, grade_for(score));
}

int add_quest(Store *store, History *history, const Tokens *tokens, Out *out,
              const char **error) {
    const char *qid = tokens->items[1];
    int tier = 0;
    int enemy = 0;
    int skill = 0;
    int time = 0;
    if (!valid_id(qid)) {
        *error = "ARG";
        return 0;
    }
    if (!parse_range(tokens->items[2], 1, 5, &tier, error)) {
        return 0;
    }
    if (!parse_range(tokens->items[3], 1, 1000, &enemy, error)) {
        return 0;
    }
    if (!parse_range(tokens->items[4], 1, 1000, &skill, error)) {
        return 0;
    }
    if (!parse_range(tokens->items[5], 1, 300, &time, error)) {
        return 0;
    }
    if (store_get(store, qid) != NULL) {
        *error = "DUPLICATE";
        return 0;
    }
    if (store->count >= store->capacity) {
        *error = "CAPACITY";
        return 0;
    }
    Quest quest;
    strcpy(quest.qid, qid);
    quest.tier = tier;
    quest.enemy = enemy;
    quest.skill = skill;
    quest.time = time;
    history_record(history, "ADD", NULL, qid);
    store_add(store, &quest);
    create_message("ADD", &quest, out);
    *error = NULL;
    return 1;
}

int update_quest(Store *store, History *history, const Tokens *tokens, Out *out,
                 const char **error) {
    const char *qid = tokens->items[1];
    char field[MAX_TOKEN_LEN];
    int low = 1;
    int high = 1;
    int value = 0;
    if (!valid_id(qid)) {
        *error = "ARG";
        return 0;
    }
    if (!parse_field(tokens->items[2], field)) {
        *error = "ARG";
        return 0;
    }
    field_range(field, &low, &high);
    if (!parse_range(tokens->items[3], low, high, &value, error)) {
        return 0;
    }
    Quest *quest = store_get(store, qid);
    if (quest == NULL) {
        *error = "NOT_FOUND";
        return 0;
    }
    history_record(history, "UPDATE", quest, qid);
    if (strcmp(field, "tier") == 0) {
        quest->tier = value;
    } else if (strcmp(field, "enemy") == 0) {
        quest->enemy = value;
    } else if (strcmp(field, "skill") == 0) {
        quest->skill = value;
    } else {
        quest->time = value;
    }
    create_message("UPDATE", quest, out);
    *error = NULL;
    return 1;
}

int delete_quest(Store *store, History *history, const Tokens *tokens, Out *out,
                 const char **error) {
    const char *qid = tokens->items[1];
    Quest *quest = NULL;
    if (!valid_id(qid)) {
        *error = "ARG";
        return 0;
    }
    quest = store_get(store, qid);
    if (quest == NULL) {
        *error = "NOT_FOUND";
        return 0;
    }
    history_record(history, "DELETE", quest, qid);
    store_remove(store, qid);
    out_append(out, "OK DELETE %s", qid);
    *error = NULL;
    return 1;
}
