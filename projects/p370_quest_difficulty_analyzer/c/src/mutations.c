#include "app.h"

void cmd_add(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    int argc = ntok - 1;
    if (argc != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    const char *qid = tokens[1];
    if (!valid_id(qid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    QuestParams params;
    if (!parse_quest_params(tokens + 2, 3, &params)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!params_in_range(&params)) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_find(store, qid) != NULL) {
        printf("ERR ID_EXISTS\n");
        return;
    }
    Quest *quest = quest_create(qid, params.enemy, params.skills, params.limit);
    if (quest == NULL) {
        printf("ERR INTERNAL\n");
        return;
    }
    if (!store_add(store, quest)) {
        free(quest->qid);
        free(quest);
        printf("ERR INTERNAL\n");
        return;
    }
    record_add(qid);
    printf("OK ADD %s\n", qid);
}

void cmd_update(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    int argc = ntok - 1;
    if (argc != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    const char *qid = tokens[1];
    Quest *quest = store_find_active(store, qid);
    if (quest == NULL) {
        printf("ERR NO_ENTRY\n");
        return;
    }
    QuestParams params;
    if (!parse_quest_params(tokens + 2, 3, &params)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!params_in_range(&params)) {
        printf("ERR RANGE\n");
        return;
    }
    Snapshot previous = quest_snapshot(quest);
    quest->enemy = params.enemy;
    quest->skills = params.skills;
    quest->timeLimit = params.limit;
    quest->revision += 1;
    record_update(qid, &previous);
    printf("OK UPDATE %s %lld\n", qid, quest->revision);
}

void cmd_delete(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    int argc = ntok - 1;
    if (argc != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    const char *qid = tokens[1];
    Quest *quest = store_find_active(store, qid);
    if (quest == NULL) {
        printf("ERR NO_ENTRY\n");
        return;
    }
    store_mark_deleted(store, qid, 1);
    record_delete(qid);
    printf("OK DELETE %s\n", qid);
}
