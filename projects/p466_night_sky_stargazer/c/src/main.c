#include "app.h"

static void cmd_add(Store *store, char **tok, int n) {
    const char *code = apply_add(store, tok, n);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    printf("OK ADD %s\n", tok[1]);
}

static void cmd_update(Store *store, char **tok, int n) {
    const char *code = apply_update(store, tok, n);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    printf("OK UPDATE %s\n", tok[1]);
}

static void cmd_delete(Store *store, char **tok, int n) {
    const char *code = apply_delete(store, tok, n);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    printf("OK DEL %s\n", tok[1]);
}

static void cmd_list(Store *store, char **tok, int n) {
    long long low = 0;
    long long high = 0;
    if (n != 4) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (strcmp(tok[1], "*") != 0 && !valid_token(tok[1], SK_CONS_MAX)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!parse_int_strict(tok[2], &low) || !parse_int_strict(tok[3], &high)) {
        printf("ERR E_ARGS\n");
        return;
    }
    int cap = store->count > 0 ? store->count : 1;
    Star *rows = (Star *)malloc(sizeof(Star) * (size_t)cap);
    if (rows == NULL) {
        printf("ERR E_ARGS\n");
        return;
    }
    int got = list_range(store, tok[1], low, high, rows);
    printf("COUNT %d\n", got);
    int i = 0;
    while (i < got) {
        printf("STAR %s %s %lld %lld %lld %s\n", rows[i].sid, rows[i].name,
               rows[i].mag, rows[i].ra, rows[i].dec, rows[i].cons);
        i += 1;
    }
    free(rows);
}

static void cmd_rank(Store *store, char **tok, int n) {
    long long k = 0;
    if (n != 3) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!parse_int_strict(tok[1], &k)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (k < 0 || k > 10000) {
        printf("ERR E_DOMAIN\n");
        return;
    }
    int key = rank_key_index(tok[2]);
    if (key < 0) {
        printf("ERR E_PARAM\n");
        return;
    }
    int cap = store->count > 0 ? store->count : 1;
    Star *rows = (Star *)malloc(sizeof(Star) * (size_t)cap);
    if (rows == NULL) {
        printf("ERR E_ARGS\n");
        return;
    }
    int got = rank_topk(store, k, key, rows);
    printf("RANK %d\n", got);
    int i = 0;
    while (i < got) {
        printf("RANK %d %s %lld\n", i + 1, rows[i].sid,
               rank_key_value(&rows[i], key));
        i += 1;
    }
    free(rows);
}

static void cmd_zoom(Store *store, char **tok, int n) {
    long long box[4];
    int i = 0;
    if (n != 5) {
        printf("ERR E_ARGS\n");
        return;
    }
    while (i < 4) {
        if (!parse_int_strict(tok[i + 1], &box[i])) {
            printf("ERR E_ARGS\n");
            return;
        }
        i += 1;
    }
    if (box[0] < 0 || box[1] > 360000 || box[2] < -90000 || box[3] > 90000) {
        printf("ERR E_DOMAIN\n");
        return;
    }
    char label[SK_ID_MAX + 1];
    long long hits = zoom_box(store, box[0], box[1], box[2], box[3], label);
    printf("ZOOM %lld %s\n", hits, label);
}

static void cmd_stats(Store *store, char **tok, int n) {
    Stats stats;
    if (n != 2) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (strcmp(tok[1], "*") != 0 && !valid_token(tok[1], SK_CONS_MAX)) {
        printf("ERR E_ARGS\n");
        return;
    }
    stats = summarize(store, tok[1]);
    printf("STATS %lld %lld %lld %lld %s %s\n", stats.count, stats.total,
           stats.mean, stats.median, stats.brightest, stats.faintest);
}

static void cmd_undo(Store *store, char **tok, int n) {
    long long count = 0;
    if (n != 2) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (!parse_int_strict(tok[1], &count)) {
        printf("ERR E_ARGS\n");
        return;
    }
    if (count < 0 || count > 100000) {
        printf("ERR E_DOMAIN\n");
        return;
    }
    long long applied = undo_journal(store, count);
    printf("UNDO %lld %lld\n", applied, journal_pending(store));
}

int dispatch_line(Store *store, char *line) {
    char *tok[16];
    int n = tok_split(line, tok, 16);
    if (n == 0) {
        return 1;
    }
    if (strcmp(tok[0], "QUIT") == 0) {
        return 0;
    }
    if (strcmp(tok[0], "ADD") == 0) {
        cmd_add(store, tok, n);
    } else if (strcmp(tok[0], "UPDATE") == 0) {
        cmd_update(store, tok, n);
    } else if (strcmp(tok[0], "DEL") == 0) {
        cmd_delete(store, tok, n);
    } else if (strcmp(tok[0], "LIST") == 0) {
        cmd_list(store, tok, n);
    } else if (strcmp(tok[0], "RANK") == 0) {
        cmd_rank(store, tok, n);
    } else if (strcmp(tok[0], "ZOOM") == 0) {
        cmd_zoom(store, tok, n);
    } else if (strcmp(tok[0], "STATS") == 0) {
        cmd_stats(store, tok, n);
    } else if (strcmp(tok[0], "UNDO") == 0) {
        cmd_undo(store, tok, n);
    } else {
        printf("ERR E_CMD\n");
    }
    return 1;
}

int main(void) {
    Store store;
    char line[8192];
    int running = 1;
    store_init(&store);
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        running = dispatch_line(&store, line);
    }
    store_free(&store);
    return 0;
}
