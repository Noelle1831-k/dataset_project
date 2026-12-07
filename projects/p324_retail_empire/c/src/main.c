#include "app.h"

static int dispatch(Store *store, History *history, int *initialized,
                    const char *verb, char *words[], int argc, char *buf,
                    size_t size, size_t *used, const char **err, int *stop) {
    *stop = 0;
    if (strcmp(verb, "QUIT") == 0) {
        if (!expect_args(argc - 1, 0, err)) {
            return 0;
        }
        emit_line(buf, size, used, "BYE");
        *stop = 1;
        return 1;
    }
    if (strcmp(verb, "INIT") == 0) {
        long long cash = 0;
        long long capacity = 0;
        if (!expect_args(argc - 1, 2, err)) {
            return 0;
        }
        if (!parse_integer(words[1], 0, MAX_MONEY, "ERR RANGE", &cash, err)) {
            return 0;
        }
        if (!parse_integer(words[2], 1, MAX_UNITS, "ERR RANGE", &capacity, err)) {
            return 0;
        }
        store_init(store, cash, (int)capacity);
        clear_history(history);
        *initialized = 1;
        emit_line(buf, size, used, "OK INIT %lld %d", cash, (int)capacity);
        return 1;
    }
    if (!*initialized) {
        *err = "ERR NO_INIT";
        return 0;
    }
    if (strcmp(verb, "ADD") == 0) {
        long long sku = 0;
        long long price = 0;
        long long cost = 0;
        long long stock = 0;
        char name[MAX_NAME_LEN + 1];
        char category[MAX_CATEGORY_LEN + 1];
        if (!expect_args(argc - 1, 6, err)) {
            return 0;
        }
        if (!parse_integer(words[1], 1, MAX_UNITS, "ERR RANGE", &sku, err)) {
            return 0;
        }
        if (!parse_word(words[2], MAX_NAME_LEN, name, sizeof(name), err)) {
            return 0;
        }
        if (!parse_integer(words[3], 1, MAX_PRICE, "ERR RANGE", &price, err)) {
            return 0;
        }
        if (!parse_integer(words[4], 1, MAX_PRICE, "ERR RANGE", &cost, err)) {
            return 0;
        }
        if (!parse_integer(words[5], 0, MAX_UNITS, "ERR RANGE", &stock, err)) {
            return 0;
        }
        if (!parse_word(words[6], MAX_CATEGORY_LEN, category, sizeof(category), err)) {
            return 0;
        }
        lower_copy(category, category, sizeof(category));
        push_snapshot(history, store);
        if (!apply_add(store, (int)sku, name, price, cost, (int)stock, category,
                       buf, size, used, err)) {
            history->count -= 1;
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "PRICE") == 0) {
        long long sku = 0;
        long long price = 0;
        if (!expect_args(argc - 1, 2, err)) {
            return 0;
        }
        if (!parse_integer(words[1], 1, MAX_UNITS, "ERR RANGE", &sku, err)) {
            return 0;
        }
        if (!parse_integer(words[2], 1, MAX_PRICE, "ERR RANGE", &price, err)) {
            return 0;
        }
        push_snapshot(history, store);
        if (!apply_price(store, (int)sku, price, buf, size, used, err)) {
            history->count -= 1;
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "BUY") == 0) {
        long long sku = 0;
        long long qty = 0;
        if (!expect_args(argc - 1, 2, err)) {
            return 0;
        }
        if (!parse_integer(words[1], 1, MAX_UNITS, "ERR RANGE", &sku, err)) {
            return 0;
        }
        if (!parse_integer(words[2], 1, MAX_UNITS, "ERR RANGE", &qty, err)) {
            return 0;
        }
        push_snapshot(history, store);
        if (!apply_buy(store, (int)sku, (int)qty, buf, size, used, err)) {
            history->count -= 1;
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "MARKET") == 0) {
        long long budget = 0;
        if (!expect_args(argc - 1, 1, err)) {
            return 0;
        }
        if (!parse_integer(words[1], 1, MAX_MONEY, "ERR RANGE", &budget, err)) {
            return 0;
        }
        push_snapshot(history, store);
        if (!apply_market(store, budget, buf, size, used, err)) {
            history->count -= 1;
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "STEP") == 0) {
        if (!expect_args(argc - 1, 0, err)) {
            return 0;
        }
        push_snapshot(history, store);
        if (!apply_step(store, buf, size, used, err)) {
            history->count -= 1;
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (!expect_args(argc - 1, 0, err)) {
            return 0;
        }
        if (!rollback(history, store)) {
            *err = "ERR NO_HISTORY";
            return 0;
        }
        emit_line(buf, size, used, "OK UNDO %d", store->turn);
        return 1;
    }
    if (strcmp(verb, "RANK") == 0) {
        long long limit = 0;
        const Product *products[MAX_PRODUCTS];
        int count = 0;
        if (argc - 1 != 1 && argc - 1 != 2) {
            *err = "ERR ARGS";
            return 0;
        }
        if (!parse_integer(words[1], 0, MAX_UNITS, "ERR RANGE", &limit, err)) {
            return 0;
        }
        if (argc - 1 == 2) {
            char category[MAX_CATEGORY_LEN + 1];
            if (!parse_word(words[2], MAX_CATEGORY_LEN, category, sizeof(category), err)) {
                return 0;
            }
            lower_copy(category, category, sizeof(category));
            count = list_category(store, category, products, MAX_PRODUCTS);
        } else {
            count = list_products(store, products, MAX_PRODUCTS);
        }
        rank_products(products, count, (int)limit, buf, size, used);
        return 1;
    }
    if (strcmp(verb, "STATS") == 0) {
        const Product *products[MAX_PRODUCTS];
        int count = 0;
        if (!expect_args(argc - 1, 0, err)) {
            return 0;
        }
        count = list_products(store, products, MAX_PRODUCTS);
        stats_lines(store, products, count, buf, size, used);
        return 1;
    }
    *err = "ERR UNKNOWN";
    return 0;
}

int main(void) {
    Store *store = (Store *)malloc(sizeof(Store));
    History history;
    int initialized = 0;
    char line[2048];
    if (store == NULL) {
        return 1;
    }
    if (!history_init(&history, HISTORY_LIMIT)) {
        free(store);
        return 1;
    }
    store_init(store, 0, 1);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char scratch[2048];
        char *words[16];
        char buf[16384];
        char verb[16];
        size_t used = 0;
        int argc = 0;
        const char *err = NULL;
        int stop = 0;
        size_t length = strlen(line);
        memcpy(scratch, line, length + 1);
        argc = split_words(scratch, words, 16);
        if (argc == 0) {
            continue;
        }
        upper_copy(words[0], verb, sizeof(verb));
        if (!is_known_command(verb)) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        if (!dispatch(store, &history, &initialized, verb, words, argc, buf,
                      sizeof(buf), &used, &err, &stop)) {
            printf("%s\n", err);
            continue;
        }
        if (used > 0) {
            fputs(buf, stdout);
        }
        if (stop) {
            break;
        }
    }
    history_free(&history);
    free(store);
    return 0;
}
