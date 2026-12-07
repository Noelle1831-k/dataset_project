#include "app.h"

static void print_error(const char *code) {
    if (code == NULL) {
        return;
    }
    if (strncmp(code, "ERR_", 4) == 0) {
        printf("ERR %s\n", code + 4);
    } else {
        printf("%s\n", code);
    }
}

static bool handle_init(Store *store, History *history, char tokens[][TOKEN_MAX],
                        int count) {
    if (count != 4) {
        print_error("ERR_ARG_COUNT");
        return false;
    }
    long long cash = 0;
    long long capacity = 0;
    long long fee = 0;
    int status = parse_integer(tokens[1], 0, MAX_CASH, &cash);
    if (status == 0) {
        status = parse_integer(tokens[2], 1, 50, &capacity);
    }
    if (status == 0) {
        status = parse_integer(tokens[3], 0, MAX_PRICE, &fee);
    }
    if (status != 0) {
        print_error(integer_error(status));
        return false;
    }
    create_store(store, cash, (int)capacity, fee);
    memset(history, 0, sizeof(History));
    printf("OK INIT cash=%lld capacity=%lld fee=%lld\n", cash, capacity, fee);
    return true;
}

static void handle_add(Store *store, History *history,
                       char tokens[][TOKEN_MAX], int count) {
    if (count != 7) {
        print_error("ERR_ARG_COUNT");
        return;
    }
    if (!is_word(tokens[1]) || !is_word(tokens[2]) || !is_word(tokens[3])) {
        print_error("ERR_WORD");
        return;
    }
    long long cost = 0;
    long long price = 0;
    long long stock = 0;
    int status = parse_integer(tokens[4], 1, MAX_PRICE, &cost);
    if (status == 0) {
        status = parse_integer(tokens[5], 1, MAX_PRICE, &price);
    }
    if (status == 0) {
        status = parse_integer(tokens[6], 0, MAX_STOCK, &stock);
    }
    if (status != 0) {
        print_error(integer_error(status));
        return;
    }
    const char *error = add_product(store, history, tokens[1], tokens[2],
                                    tokens[3], cost, price, stock);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("OK ADD id=%s stock=%lld cash=%lld\n", tokens[1], stock, store->cash);
}

static void handle_update(Store *store, History *history,
                          char tokens[][TOKEN_MAX], int count) {
    if (count != 5) {
        print_error("ERR_ARG_COUNT");
        return;
    }
    if (!is_word(tokens[1])) {
        print_error("ERR_WORD");
        return;
    }
    long long price = 0;
    long long stock = 0;
    long long promo = 0;
    int status = parse_integer(tokens[2], 1, MAX_PRICE, &price);
    if (status == 0) {
        status = parse_integer(tokens[3], 0, MAX_STOCK, &stock);
    }
    if (status == 0) {
        status = parse_integer(tokens[4], 0, 9000, &promo);
    }
    if (status != 0) {
        print_error(integer_error(status));
        return;
    }
    const char *error = update_product(store, history, tokens[1], price,
                                       stock, promo);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("OK UPDATE id=%s price=%lld stock=%lld promo=%lld cash=%lld\n",
           tokens[1], price, stock, promo, store->cash);
}

static void handle_delete(Store *store, History *history,
                          char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        print_error("ERR_ARG_COUNT");
        return;
    }
    if (!is_word(tokens[1])) {
        print_error("ERR_WORD");
        return;
    }
    const char *error = delete_product(store, history, tokens[1]);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("OK DELETE id=%s products=%d cash=%lld\n", tokens[1], store->count,
           store->cash);
}

static void handle_advance(Store *store, History *history,
                           char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        print_error("ERR_ARG_COUNT");
        return;
    }
    long long days = 0;
    int status = parse_integer(tokens[1], 1, MAX_DAYS, &days);
    if (status != 0) {
        print_error(integer_error(status));
        return;
    }
    AdvanceSummary summary;
    advance_days(store, history, (int)days, &summary);
    printf("OK ADVANCE days=%lld sold=%lld revenue=%lld fees=%lld cash=%lld\n",
           days, summary.sold, summary.revenue, summary.fees, store->cash);
}

static void handle_undo(Store *store, History *history,
                        char tokens[][TOKEN_MAX], int count) {
    if (count > 2) {
        print_error("ERR_ARG_COUNT");
        return;
    }
    long long requested = 1;
    if (count == 2) {
        int status = parse_integer(tokens[1], 1, MAX_HISTORY, &requested);
        if (status != 0) {
            print_error(integer_error(status));
            return;
        }
    }
    const char *error = undo_last(store, history, (int)requested);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("OK UNDO reverted=%lld cash=%lld products=%d\n", requested,
           store->cash, store->count);
}

int main(void) {
    Store store;
    History history;
    empty_store(&store);
    memset(&history, 0, sizeof(History));
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            print_error("ERR_ARG_COUNT");
            continue;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            handle_init(&store, &history, tokens, count);
            continue;
        }
        if (!store.ready) {
            print_error("ERR_NO_INIT");
            continue;
        }
        if (strcmp(tokens[0], "ADD") == 0) {
            handle_add(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            handle_update(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "DELETE") == 0) {
            handle_delete(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "ADVANCE") == 0) {
            handle_advance(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            handle_undo(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            const char *error = run_query(&store, tokens, count);
            if (error != NULL) {
                print_error(error);
            }
        } else {
            print_error("ERR_UNKNOWN");
        }
    }
    return 0;
}
