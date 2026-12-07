#include "app.h"

static int by_id(const void *left, const void *right) {
    const Product *a = *(const Product * const *)left;
    const Product *b = *(const Product * const *)right;
    return strcmp(a->id, b->id);
}

static void format_row(const Product *product, char *out, size_t capacity) {
    snprintf(out, capacity,
             "P id=%s name=%s category=%s stock=%lld price=%lld "
             "eff=%lld promo=%lld sold=%lld revenue=%lld profit=%lld",
             product->id, product->name, product->category, product->stock,
             product->price, effective_price(product), product->promo,
             product->sold, product->revenue, product_profit(product));
}

static int select_rows(const Store *store, const char *category,
                       long long max_price, const Product **rows) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        const Product *product = &store->products[index];
        index += 1;
        if (strcmp(category, "*") != 0
            && strcmp(product->category, category) != 0) {
            continue;
        }
        if (max_price >= 0 && product->price > max_price) {
            continue;
        }
        rows[count] = product;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Product *), by_id);
    return count;
}

static int search_rows(const Store *store, const char *term,
                       const Product **rows) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        const Product *product = &store->products[index];
        index += 1;
        if (strstr(product->id, term) == NULL
            && strstr(product->name, term) == NULL) {
            continue;
        }
        rows[count] = product;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Product *), by_id);
    return count;
}

static void print_rows(const Product **rows, int count) {
    char line[512];
    int index = 0;
    while (index < count) {
        format_row(rows[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
    printf("DONE count=%d\n", count);
}

const char *run_query(const Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count < 2) {
        return "ERR_ARG_COUNT";
    }
    const char *mode = tokens[1];
    if (strcmp(mode, "ALL") == 0) {
        if (count != 2) {
            return "ERR_ARG_COUNT";
        }
        const Product *rows[MAX_PRODUCTS];
        int size = select_rows(store, "*", -1, rows);
        print_rows(rows, size);
        return NULL;
    }
    if (strcmp(mode, "FILTER") == 0) {
        if (count != 4) {
            return "ERR_ARG_COUNT";
        }
        const char *category = tokens[2];
        if (strcmp(category, "*") != 0 && !is_word(category)) {
            return "ERR_WORD";
        }
        long long ceiling = 0;
        int status = parse_integer(tokens[3], -1, MAX_PRICE, &ceiling);
        if (status != 0) {
            return integer_error(status);
        }
        const Product *rows[MAX_PRODUCTS];
        int size = select_rows(store, category, ceiling, rows);
        print_rows(rows, size);
        return NULL;
    }
    if (strcmp(mode, "TOP") == 0) {
        if (count < 3 || count > 4) {
            return "ERR_ARG_COUNT";
        }
        long long limit = 0;
        int status = parse_integer(tokens[2], 1, 100, &limit);
        if (status != 0) {
            return integer_error(status);
        }
        const char *category = "*";
        if (count == 4) {
            category = tokens[3];
            if (strcmp(category, "*") != 0 && !is_word(category)) {
                return "ERR_WORD";
            }
        }
        RankedProduct ranked[MAX_PRODUCTS];
        int size = top_products(store, (int)limit, category, ranked,
                                MAX_PRODUCTS);
        int index = 0;
        while (index < size) {
            const Product *product = &ranked[index].product;
            printf("R rank=%d id=%s profit=%lld sold=%lld\n", index + 1,
                   product->id, ranked[index].profit, product->sold);
            index += 1;
        }
        printf("DONE count=%d\n", size);
        return NULL;
    }
    if (strcmp(mode, "FIND") == 0) {
        if (count != 3) {
            return "ERR_ARG_COUNT";
        }
        const char *term = tokens[2];
        size_t length = strlen(term);
        if (length == 0 || length > 32) {
            return "ERR_WORD";
        }
        const Product *rows[MAX_PRODUCTS];
        int size = search_rows(store, term, rows);
        print_rows(rows, size);
        return NULL;
    }
    if (strcmp(mode, "STATS") == 0) {
        if (count != 2) {
            return "ERR_ARG_COUNT";
        }
        char line[512];
        build_stats(store, line, sizeof(line));
        printf("%s\n", line);
        return NULL;
    }
    return "ERR_MODE";
}
