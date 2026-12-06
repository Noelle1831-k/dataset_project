#include "app.h"

#define SENT_MIN (-10000LL)
#define SENT_MAX 10000LL
#define MAX_VIEWS 1000000000000LL

static void title_of(char tokens[][MAX_TOKEN], int n, char *out, int out_size) {
    int len = 0;
    out[0] = '\0';
    for (int i = 5; i < n; i += 1) {
        if (i > 5) {
            if (len < out_size - 1) {
                out[len] = ' ';
                len += 1;
            }
        }
        for (int j = 0; tokens[i][j] != '\0' && len < out_size - 1; j += 1) {
            out[len] = tokens[i][j];
            len += 1;
        }
    }
    out[len] = '\0';
}

void cmd_add(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
             char *out, int out_size) {
    long long sentiment = 0;
    long long views = 0;
    if (n < 6) {
        snprintf(out, (size_t) out_size, "ERR BAD_ARGS");
        return;
    }
    if (!is_valid_id(tokens[1])) {
        snprintf(out, (size_t) out_size, "ERR BAD_ID");
        return;
    }
    if (!is_valid_category(tokens[2])) {
        snprintf(out, (size_t) out_size, "ERR BAD_CATEGORY");
        return;
    }
    if (!parse_int(tokens[3], &sentiment)) {
        snprintf(out, (size_t) out_size, "ERR BAD_NUM");
        return;
    }
    if (sentiment < SENT_MIN || sentiment > SENT_MAX) {
        snprintf(out, (size_t) out_size, "ERR BAD_SENT");
        return;
    }
    if (!parse_int(tokens[4], &views)) {
        snprintf(out, (size_t) out_size, "ERR BAD_NUM");
        return;
    }
    if (views < 0) {
        snprintf(out, (size_t) out_size, "ERR BAD_VIEWS");
        return;
    }
    if (find_item(g, tokens[1]) != NULL) {
        snprintf(out, (size_t) out_size, "ERR DUP_ID");
        return;
    }
    Item item;
    memset(&item, 0, sizeof(Item));
    strcpy(item.ident, tokens[1]);
    strcpy(item.category, tokens[2]);
    title_of(tokens, n, item.title, MAX_TITLE);
    item.sentiment = sentiment;
    item.views = views > MAX_VIEWS ? MAX_VIEWS : views;
    item.reactions = 0;
    item.created_at = tick(g);
    insert_item(g, &item);
    record_frame(h, OP_ADD, &item);
    snprintf(out, (size_t) out_size, "OK ADD %s %lld", tokens[1],
             score_of(&item, g->clock));
}

void cmd_view(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
              char *out, int out_size) {
    long long amount = 0;
    if (n != 3) {
        snprintf(out, (size_t) out_size, "ERR BAD_ARGS");
        return;
    }
    if (!is_valid_id(tokens[1])) {
        snprintf(out, (size_t) out_size, "ERR BAD_ID");
        return;
    }
    Item *item = find_item(g, tokens[1]);
    if (item == NULL) {
        snprintf(out, (size_t) out_size, "ERR NO_ID");
        return;
    }
    if (!parse_int(tokens[2], &amount)) {
        snprintf(out, (size_t) out_size, "ERR BAD_NUM");
        return;
    }
    if (amount < 0) {
        snprintf(out, (size_t) out_size, "ERR BAD_VIEWS");
        return;
    }
    record_frame(h, OP_UPD, item);
    tick(g);
    item->views += amount;
    if (item->views > MAX_VIEWS) {
        item->views = MAX_VIEWS;
    }
    snprintf(out, (size_t) out_size, "OK VIEW %s %lld %lld", tokens[1],
             item->views, score_of(item, g->clock));
}

void cmd_react(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
               char *out, int out_size) {
    long long delta = 0;
    if (n != 3) {
        snprintf(out, (size_t) out_size, "ERR BAD_ARGS");
        return;
    }
    if (!is_valid_id(tokens[1])) {
        snprintf(out, (size_t) out_size, "ERR BAD_ID");
        return;
    }
    Item *item = find_item(g, tokens[1]);
    if (item == NULL) {
        snprintf(out, (size_t) out_size, "ERR NO_ID");
        return;
    }
    if (!parse_int(tokens[2], &delta)) {
        snprintf(out, (size_t) out_size, "ERR BAD_NUM");
        return;
    }
    record_frame(h, OP_UPD, item);
    tick(g);
    item->sentiment = clamp_ll(item->sentiment + delta, SENT_MIN, SENT_MAX);
    item->reactions += 1;
    snprintf(out, (size_t) out_size, "OK REACT %s %lld %lld", tokens[1],
             item->sentiment, score_of(item, g->clock));
}

void cmd_del(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
             char *out, int out_size) {
    if (n != 2) {
        snprintf(out, (size_t) out_size, "ERR BAD_ARGS");
        return;
    }
    if (!is_valid_id(tokens[1])) {
        snprintf(out, (size_t) out_size, "ERR BAD_ID");
        return;
    }
    Item *item = find_item(g, tokens[1]);
    if (item == NULL) {
        snprintf(out, (size_t) out_size, "ERR NO_ID");
        return;
    }
    record_frame(h, OP_DEL, item);
    tick(g);
    remove_item(g, tokens[1]);
    snprintf(out, (size_t) out_size, "OK DEL %s", tokens[1]);
}
