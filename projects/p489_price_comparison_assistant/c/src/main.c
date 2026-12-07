#include "app.h"

static void print_err(const char *code) {
    printf("ERR %s\n", code);
}

static void uppercase(char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

static int handle_add(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    Record rec;
    const char *err = NULL;
    if (!create_offer(&engine->store, tokens, n, &rec, &err)) {
        print_err(err);
        return 0;
    }
    history_record(&engine->history, &rec);
    printf("OK ADD %s\n", tokens[1]);
    return 0;
}

static int handle_offer(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    Record rec;
    const char *err = NULL;
    if (!set_field(&engine->store, tokens, n, &rec, &err)) {
        print_err(err);
        return 0;
    }
    history_record(&engine->history, &rec);
    printf("OK OFFER %s\n", tokens[1]);
    return 0;
}

static int handle_update(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    Record rec;
    const char *err = NULL;
    if (!replace_fields(&engine->store, tokens, n, &rec, &err)) {
        print_err(err);
        return 0;
    }
    history_record(&engine->history, &rec);
    printf("OK UPDATE %s\n", tokens[1]);
    return 0;
}

static int handle_delete(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    Record rec;
    const char *err = NULL;
    if (!delete_offer(&engine->store, tokens, n, &rec, &err)) {
        print_err(err);
        return 0;
    }
    history_record(&engine->history, &rec);
    printf("OK DELETE %s\n", tokens[1]);
    return 0;
}

static int handle_query(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    Filters filters;
    if (!parse_filters(tokens, n, &filters)) {
        print_err("BAD_ARG");
        return 0;
    }
    int cap = engine->store.count + 1;
    Offer *rows = (Offer *)malloc(sizeof(Offer) * (size_t)cap);
    if (rows == NULL) {
        print_err("BAD_ARG");
        return 0;
    }
    int count = collect_offers(&engine->store, &filters, rows, cap);
    sort_offers(rows, count);
    char buf[160];
    for (int i = 0; i < count; i += 1) {
        format_offer(&rows[i], buf, sizeof(buf));
        printf("%s\n", buf);
    }
    printf("COUNT %d\n", count);
    free(rows);
    return 0;
}

static int handle_top(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    if (n != 3 || !is_ident(tokens[1])) {
        print_err("BAD_ARG");
        return 0;
    }
    long long k = 0;
    if (!parse_range(tokens[2], 1, 100, &k)) {
        print_err("BAD_ARG");
        return 0;
    }
    int cap = engine->store.count + 1;
    Offer *rows = (Offer *)malloc(sizeof(Offer) * (size_t)cap);
    if (rows == NULL) {
        print_err("BAD_ARG");
        return 0;
    }
    int count = 0;
    for (int i = 0; i < engine->store.count; i += 1) {
        const Offer *offer = &engine->store.items[i];
        if (strcmp(offer->product, tokens[1]) != 0) {
            continue;
        }
        if (!offer_buyable(offer)) {
            continue;
        }
        rows[count] = *offer;
        count += 1;
    }
    int picked = top_k(rows, count, k);
    char buf[160];
    for (int i = 0; i < picked; i += 1) {
        format_ranked(i + 1, &rows[i], buf, sizeof(buf));
        printf("%s\n", buf);
    }
    printf("COUNT %d\n", picked);
    free(rows);
    return 0;
}

static int handle_stats(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    if (n != 2 || !is_ident(tokens[1])) {
        print_err("BAD_ARG");
        return 0;
    }
    print_report(&engine->store, tokens[1]);
    return 0;
}

static int handle_undo(Engine *engine, char tokens[TOK_COUNT][TOK_MAX], int n) {
    long long count = 1;
    if (n == 2) {
        if (!parse_range(tokens[1], 1, 1000, &count)) {
            print_err("BAD_ARG");
            return 0;
        }
    } else if (n > 2) {
        print_err("BAD_ARG");
        return 0;
    }
    int applied = history_undo(&engine->history, &engine->store, (int)count);
    printf("UNDONE %d\n", applied);
    printf("SIZE %d\n", store_size(&engine->store));
    return 0;
}

static int handle_savings(char tokens[TOK_COUNT][TOK_MAX], int n) {
    if (n != 3) {
        print_err("BAD_ARG");
        return 0;
    }
    long long ref = 0;
    long long best = 0;
    if (!parse_int(tokens[1], &ref) || !parse_int(tokens[2], &best)) {
        print_err("BAD_ARG");
        return 0;
    }
    if (ref < 0 || best < 0) {
        print_err("BAD_ARG");
        return 0;
    }
    printf("SAVINGS %lld\n", savings(ref, best));
    return 0;
}

int dispatch_line(Engine *engine, const char *line) {
    char tokens[TOK_COUNT][TOK_MAX];
    int n = tokenize_line(line, tokens);
    if (n == 0) {
        return 0;
    }
    uppercase(tokens[0]);
    if (strcmp(tokens[0], "QUIT") == 0) {
        return 1;
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        return handle_add(engine, tokens, n);
    }
    if (strcmp(tokens[0], "OFFER") == 0) {
        return handle_offer(engine, tokens, n);
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        return handle_update(engine, tokens, n);
    }
    if (strcmp(tokens[0], "DELETE") == 0) {
        return handle_delete(engine, tokens, n);
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        return handle_query(engine, tokens, n);
    }
    if (strcmp(tokens[0], "TOP") == 0) {
        return handle_top(engine, tokens, n);
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        return handle_stats(engine, tokens, n);
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        return handle_undo(engine, tokens, n);
    }
    if (strcmp(tokens[0], "SAVINGS") == 0) {
        return handle_savings(tokens, n);
    }
    if (strcmp(tokens[0], "SIZE") == 0) {
        if (n != 1) {
            print_err("BAD_ARG");
            return 0;
        }
        printf("SIZE %d\n", store_size(&engine->store));
        return 0;
    }
    if (strcmp(tokens[0], "DEPTH") == 0) {
        if (n != 1) {
            print_err("BAD_ARG");
            return 0;
        }
        printf("DEPTH %d\n", history_depth(&engine->history));
        return 0;
    }
    print_err("BAD_CMD");
    return 0;
}

int main(void) {
    Engine engine;
    store_init(&engine.store);
    history_init(&engine.history);
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int quit = dispatch_line(&engine, line);
        if (quit) {
            break;
        }
    }
    history_free(&engine.history);
    store_free(&engine.store);
    return 0;
}
