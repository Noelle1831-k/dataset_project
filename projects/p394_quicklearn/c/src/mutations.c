#include "app.h"

bool validate_title(const char *title) {
    if (title == NULL) {
        return false;
    }
    size_t len = strlen(title);
    if (len == 0 || len > (size_t)TITLE_MAX) {
        return false;
    }
    return true;
}

void cmd_add(Store *store, History *hist, char *tokens[], int count) {
    if (count < 7) {
        printf("ERR SYNTAX\n");
        return;
    }
    char cid[ID_MAX + 1];
    char category[ID_MAX + 1];
    char title[TITLE_MAX + 1];
    int difficulty = 0;
    int minutes = 0;
    int score = 0;
    if (!parse_id(tokens[1], cid) || !parse_category(tokens[2], category)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_range(tokens[3], 1, 5, &difficulty)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_range(tokens[4], 1, 1440, &minutes)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_range(tokens[5], 0, 100, &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!join_title(tokens, count, 6, title)) {
        printf("ERR ARG\n");
        return;
    }
    if (!validate_title(title)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_find(store, cid) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (store_count(store) >= MAX_CARDS) {
        printf("ERR CAP\n");
        return;
    }
    history_push(hist, store);
    Card card;
    memset(&card, 0, sizeof(card));
    copy_str(card.cid, sizeof(card.cid), cid);
    copy_str(card.category, sizeof(card.category), category);
    card.difficulty = difficulty;
    card.minutes = minutes;
    card.score = score;
    copy_str(card.title, sizeof(card.title), title);
    store_insert(store, &card);
    printf("OK %s %d\n", cid, store_count(store));
}

void cmd_update(Store *store, History *hist, char *tokens[], int count) {
    if (count < 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    char cid[ID_MAX + 1];
    int difficulty = 0;
    int minutes = 0;
    int score = 0;
    if (!parse_id(tokens[1], cid)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_range(tokens[2], 1, 5, &difficulty)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_range(tokens[3], 1, 1440, &minutes)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_range(tokens[4], 0, 100, &score)) {
        printf("ERR ARG\n");
        return;
    }
    char title[TITLE_MAX + 1];
    bool has_title = false;
    if (count >= 6) {
        if (!join_title(tokens, count, 5, title)) {
            printf("ERR ARG\n");
            return;
        }
        if (!validate_title(title)) {
            printf("ERR ARG\n");
            return;
        }
        has_title = true;
    }
    Card *card = store_find(store, cid);
    if (card == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    history_push(hist, store);
    card->difficulty = difficulty;
    card->minutes = minutes;
    card->score = score;
    if (has_title && strlen(title) > 0) {
        copy_str(card->title, sizeof(card->title), title);
    }
    printf("OK %s %d\n", cid, store_count(store));
}

void cmd_delete(Store *store, History *hist, char *tokens[], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    char cid[ID_MAX + 1];
    if (!parse_id(tokens[1], cid)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_find(store, cid) == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    history_push(hist, store);
    store_remove(store, cid);
    printf("OK %s %d\n", cid, store_count(store));
}
