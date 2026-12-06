#include "app.h"

static void to_upper(const char *src, char *dst) {
    int i = 0;
    while (src[i] != '\0' && i < MAX_TOKEN - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char) (ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

static void handle_trend(Globals *g, char tokens[][MAX_TOKEN], int n) {
    long long limit = 0;
    if (n != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_int(tokens[1], &limit)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (limit < 1) {
        printf("ERR BAD_K\n");
        return;
    }
    Item *buf = (Item *) malloc(sizeof(Item) * (size_t) (g->count > 0 ? g->count : 1));
    int total = top_k(g, limit, buf, g->count);
    printf("TREND %d\n", total);
    for (int i = 0; i < total; i += 1) {
        printf("%d %s %lld\n", i + 1, buf[i].ident, score_of(&buf[i], g->clock));
    }
    free(buf);
}

static void handle_list(Globals *g, char tokens[][MAX_TOKEN], int n) {
    long long min_score = 0;
    if (n != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (strcmp(tokens[1], "*") != 0 && !is_valid_category(tokens[1])) {
        printf("ERR BAD_CATEGORY\n");
        return;
    }
    if (!parse_int(tokens[2], &min_score)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    Scored *buf = (Scored *) malloc(sizeof(Scored) * (size_t) (g->count > 0 ? g->count : 1));
    int total = list_articles(g, tokens[1], min_score, buf, g->count);
    printf("LIST %d\n", total);
    for (int i = 0; i < total; i += 1) {
        printf("%d %s %lld\n", i + 1, buf[i].ident, buf[i].score);
    }
    free(buf);
}

static void handle_score(Globals *g, char tokens[][MAX_TOKEN], int n) {
    long long age = 0;
    if (n != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!is_valid_id(tokens[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Item *item = find_item(g, tokens[1]);
    if (item == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    age = g->clock - item->created_at;
    if (age < 0) {
        age = 0;
    }
    printf("SCORE %s %lld %lld %lld %lld %lld %s\n", tokens[1],
           score_of(item, g->clock), item->views, item->sentiment,
           item->reactions, age, item->category);
}

static void handle_relate(Globals *g, char tokens[][MAX_TOKEN], int n) {
    long long limit = 0;
    if (n != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!is_valid_id(tokens[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (find_item(g, tokens[1]) == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    if (!parse_int(tokens[2], &limit)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (limit < 1) {
        printf("ERR BAD_K\n");
        return;
    }
    Scored *buf = (Scored *) malloc(sizeof(Scored) * (size_t) (g->count > 0 ? g->count : 1));
    int total = related(g, tokens[1], limit, buf, g->count);
    printf("RELATE %d\n", total);
    for (int i = 0; i < total; i += 1) {
        printf("%d %s %lld\n", i + 1, buf[i].ident, buf[i].score);
    }
    free(buf);
}

static void dispatch(Globals *g, History *h, char tokens[][MAX_TOKEN], int n) {
    char command[MAX_TOKEN];
    char out[512];
    if (n <= 0) {
        return;
    }
    to_upper(tokens[0], command);
    if (strcmp(command, "ADD") == 0) {
        cmd_add(g, h, tokens, n, out, 512);
        printf("%s\n", out);
    } else if (strcmp(command, "VIEW") == 0) {
        cmd_view(g, h, tokens, n, out, 512);
        printf("%s\n", out);
    } else if (strcmp(command, "REACT") == 0) {
        cmd_react(g, h, tokens, n, out, 512);
        printf("%s\n", out);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(g, h, tokens, n, out, 512);
        printf("%s\n", out);
    } else if (strcmp(command, "TREND") == 0) {
        handle_trend(g, tokens, n);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(g, tokens, n);
    } else if (strcmp(command, "SCORE") == 0) {
        handle_score(g, tokens, n);
    } else if (strcmp(command, "RELATE") == 0) {
        handle_relate(g, tokens, n);
    } else if (strcmp(command, "STATS") == 0) {
        if (n != 1) {
            printf("ERR BAD_ARGS\n");
        } else {
            stats_line(g, out, 512);
            printf("%s\n", out);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        Frame frame;
        if (n != 1) {
            printf("ERR BAD_ARGS\n");
        } else if (!undo_last(g, h, &frame)) {
            printf("ERR EMPTY_HISTORY\n");
        } else if (frame.op == OP_ADD) {
            printf("UNDO ADD %s\n", frame.snapshot.ident);
        } else if (frame.op == OP_DEL) {
            printf("UNDO DEL %s\n", frame.snapshot.ident);
        } else {
            printf("UNDO UPD %s\n", frame.snapshot.ident);
        }
    } else {
        printf("ERR BAD_CMD\n");
    }
}

int main(void) {
    Globals g;
    History h;
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char line[1024];
    char command[MAX_TOKEN];
    store_init(&g);
    history_init(&h);
    while (fgets(line, (int) sizeof(line), stdin) != NULL) {
        int n = split_tokens(line, tokens, MAX_TOKENS);
        if (n <= 0) {
            continue;
        }
        to_upper(tokens[0], command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&g, &h, tokens, n);
    }
    history_free(&h);
    store_free(&g);
    return 0;
}
