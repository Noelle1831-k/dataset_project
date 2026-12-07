#include "app.h"

static void fill_frame(Frame *frame, const char *op, const char *cid) {
    memset(frame, 0, sizeof(Frame));
    memcpy(frame->op, op, strlen(op) + 1);
    memcpy(frame->cid, cid, strlen(cid) + 1);
}

void cmd_init(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
              int ntokens) {
    long long budget = 0;
    if (ntokens != 2 || !is_int_tok(tokens[1])) {
        printf("ERR INIT\n");
        return;
    }
    budget = to_int_tok(tokens[1]);
    if (!in_range_ll(budget, 1, 100000)) {
        printf("ERR INIT\n");
        return;
    }
    store_reset(store, budget);
    hist_clear(hist);
    printf("OK INIT %lld\n", budget);
}

void cmd_create(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
                int ntokens) {
    Character ch;
    Frame frame;
    if (ntokens != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_word_tok(tokens[1], 16) || !is_word_tok(tokens[2], 16)) {
        printf("ERR ARGS\n");
        return;
    }
    if (race_index(tokens[3]) < 0 || class_index(tokens[4]) < 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (store_lookup(store, tokens[1]) != NULL) {
        printf("ERR DUPLICATE\n");
        return;
    }
    make_character(&ch, tokens[1], tokens[2], tokens[3], tokens[4]);
    if (store_add(store, &ch) < 0) {
        printf("ERR ARGS\n");
        return;
    }
    fill_frame(&frame, "CREATE", tokens[1]);
    hist_push(hist, &frame);
    printf("OK CREATE %s\n", tokens[1]);
}

void cmd_set(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
             int ntokens) {
    int idx = 0;
    int prev = 0;
    int *slot = NULL;
    Character *ch = NULL;
    Frame frame;
    long long value = 0;
    if (ntokens != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_word_tok(tokens[1], 16)) {
        printf("ERR ARGS\n");
        return;
    }
    idx = attr_index(tokens[2]);
    if (idx < 0) {
        printf("ERR VALUE\n");
        return;
    }
    if (!is_int_tok(tokens[3])) {
        printf("ERR VALUE\n");
        return;
    }
    value = to_int_tok(tokens[3]);
    if (!in_range_ll(value, 1, 999)) {
        printf("ERR VALUE\n");
        return;
    }
    ch = store_lookup(store, tokens[1]);
    if (ch == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    slot = attr_slot(ch, idx);
    prev = *slot;
    if (prev == (int)value) {
        printf("OK SET %s %s %lld\n", tokens[1], tokens[2], value);
        return;
    }
    *slot = (int)value;
    fill_frame(&frame, "SET", tokens[1]);
    memcpy(frame.attr, tokens[2], strlen(tokens[2]) + 1);
    frame.prev = prev;
    hist_push(hist, &frame);
    printf("OK SET %s %s %lld\n", tokens[1], tokens[2], value);
}

void cmd_equip(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
               int ntokens) {
    Character *ch = NULL;
    Frame frame;
    int i = 0;
    if (ntokens != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_word_tok(tokens[1], 16) || !is_word_tok(tokens[2], 12)) {
        printf("ERR ARGS\n");
        return;
    }
    ch = store_lookup(store, tokens[1]);
    if (ch == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (ch->eqcount >= 4) {
        printf("ERR FULL\n");
        return;
    }
    for (i = 0; i < ch->eqcount; i += 1) {
        if (strcmp(ch->equipped[i], tokens[2]) == 0) {
            printf("ERR DUPLICATE\n");
            return;
        }
    }
    memcpy(ch->equipped[ch->eqcount], tokens[2], strlen(tokens[2]) + 1);
    ch->eqcount += 1;
    fill_frame(&frame, "EQUIP", tokens[1]);
    memcpy(frame.item, tokens[2], strlen(tokens[2]) + 1);
    hist_push(hist, &frame);
    printf("OK EQUIP %s %s\n", tokens[1], tokens[2]);
}

void cmd_levelup(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
                 int ntokens) {
    Character *ch = NULL;
    Frame frame;
    long long n = 0;
    long long cost = 0;
    if (ntokens != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_word_tok(tokens[1], 16) || !is_int_tok(tokens[2])) {
        printf("ERR ARGS\n");
        return;
    }
    n = to_int_tok(tokens[2]);
    if (!in_range_ll(n, 1, 20)) {
        printf("ERR RANGE\n");
        return;
    }
    ch = store_lookup(store, tokens[1]);
    if (ch == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    cost = n * 3;
    if (cost > store->points) {
        printf("ERR POINTS\n");
        return;
    }
    ch->level = ch->level + (int)n;
    store->points = store->points - cost;
    fill_frame(&frame, "LEVELUP", tokens[1]);
    frame.count = (int)n;
    hist_push(hist, &frame);
    printf("OK LEVELUP %s %d %lld\n", tokens[1], ch->level, store->points);
}

void cmd_del(Store *store, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN],
             int ntokens) {
    Character *ch = NULL;
    Frame frame;
    int pos = 0;
    if (ntokens != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_word_tok(tokens[1], 16)) {
        printf("ERR ARGS\n");
        return;
    }
    ch = store_lookup(store, tokens[1]);
    if (ch == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    pos = store_index_of(store, tokens[1]);
    if (pos < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    fill_frame(&frame, "DEL", tokens[1]);
    frame.pos = pos;
    frame.has_snap = 1;
    frame.snap = *ch;
    store_remove_at(store, pos, NULL);
    hist_push(hist, &frame);
    printf("OK DEL %s\n", tokens[1]);
}
