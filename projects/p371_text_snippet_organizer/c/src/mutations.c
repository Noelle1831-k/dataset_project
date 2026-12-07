#include "app.h"

void op_add(Store *st, History *hist, const Tokens *args) {
    if (args->count < 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    char desc[MAX_DESC_LEN + 1];
    int dlen = join_words(args, 5, desc, MAX_DESC_LEN + 1);
    int chars = 0;
    int score = 0;
    if (!valid_id(args->words[0]) || !valid_tag(args->words[1]) ||
        !valid_lang(args->words[2])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(args->words[3], &chars) || !parse_int(args->words[4], &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(chars, 0, 1000000) || !in_range(score, 0, 10000)) {
        printf("ERR ARG\n");
        return;
    }
    if (dlen > MAX_DESC_LEN || !valid_text(desc, MAX_DESC_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_get(st, args->words[0]) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (store_full(st)) {
        printf("ERR FULL\n");
        return;
    }
    hist_record(hist, "ADD", args->words[0], NULL);
    Item item;
    memset(&item, 0, sizeof(Item));
    strcpy(item.id, args->words[0]);
    strcpy(item.tag, args->words[1]);
    strcpy(item.lang, args->words[2]);
    item.chars = chars;
    item.score = score;
    strcpy(item.desc, desc);
    store_put(st, &item);
    printf("OK ADD %s %d\n", item.id, store_count(st));
}

void op_upd(Store *st, History *hist, const Tokens *args) {
    if (args->count < 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    char desc[MAX_DESC_LEN + 1];
    int dlen = join_words(args, 3, desc, MAX_DESC_LEN + 1);
    int chars = 0;
    int score = 0;
    if (!valid_id(args->words[0])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(args->words[1], &chars) || !parse_int(args->words[2], &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(chars, 0, 1000000) || !in_range(score, 0, 10000)) {
        printf("ERR ARG\n");
        return;
    }
    if (dlen > MAX_DESC_LEN || !valid_text(desc, MAX_DESC_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    Item *item = store_get(st, args->words[0]);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    hist_record(hist, "UPD", args->words[0], item);
    item->chars = chars;
    item->score = score;
    strcpy(item->desc, desc);
    printf("OK UPD %s %d\n", item->id, score);
}

void op_retag(Store *st, History *hist, const Tokens *args) {
    if (args->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->words[0]) || !valid_tag(args->words[1])) {
        printf("ERR ARG\n");
        return;
    }
    Item *item = store_get(st, args->words[0]);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    hist_record(hist, "RETAG", args->words[0], item);
    strcpy(item->tag, args->words[1]);
    printf("OK RETAG %s %s\n", item->id, args->words[1]);
}

void op_del(Store *st, History *hist, const Tokens *args) {
    if (args->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->words[0])) {
        printf("ERR ARG\n");
        return;
    }
    Item *item = store_get(st, args->words[0]);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    hist_record(hist, "DEL", args->words[0], item);
    store_drop(st, args->words[0]);
    printf("OK DEL %s %d\n", args->words[0], store_count(st));
}
