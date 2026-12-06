#include "app.h"

static Product **allocate_pool(State *state) {
    int capacity = state->count > 0 ? state->count : 1;
    return (Product **)malloc(sizeof(Product *) * (size_t)capacity);
}

static void run_search(State *state, char **tokens, int count) {
    if (!require_arity(tokens, count, 2)) {
        printf("ERR ARGS\n");
        return;
    }
    Product **pool = allocate_pool(state);
    if (pool == NULL) {
        return;
    }
    int found = collect_search(state, tokens[1], pool, state->count);
    search_order(pool, found);
    printf("RESULT %d\n", found);
    int index = 0;
    while (index < found) {
        Product *product = pool[index];
        printf("%s %s %s %lld %lld\n", product->id, product->name, product->category,
               best_price(product), effective_rating(product));
        index += 1;
    }
    free(pool);
}

static void run_filter(State *state, char **tokens, int count) {
    if (!require_arity(tokens, count, 5)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *error = NULL;
    long long min_price = parse_bounded(tokens[2], 0, MAX_PRICE, &error);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    long long max_price = parse_bounded(tokens[3], 0, MAX_PRICE, &error);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    long long min_rating = parse_bounded(tokens[4], 0, MAX_RATING, &error);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    if (max_price < min_price) {
        printf("ERR RANGE\n");
        return;
    }
    Product **pool = allocate_pool(state);
    if (pool == NULL) {
        return;
    }
    int found = collect_filter(state, tokens[1], min_price, max_price, min_rating,
                               pool, state->count);
    filter_order(pool, found);
    printf("RESULT %d\n", found);
    int index = 0;
    while (index < found) {
        Product *product = pool[index];
        printf("%s %lld %lld %s\n", product->id, best_price(product),
               effective_rating(product), product->category);
        index += 1;
    }
    free(pool);
}

static void run_top(State *state, char **tokens, int count) {
    if (!require_arity(tokens, count, 3)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *error = NULL;
    long long limit = parse_bounded(tokens[1], 1, 100, &error);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    Product **pool = allocate_pool(state);
    if (pool == NULL) {
        return;
    }
    int found = top_products(state, limit, tokens[2], pool, state->count);
    printf("RESULT %d\n", found);
    int index = 0;
    while (index < found) {
        Product *product = pool[index];
        printf("%d %s %lld\n", index + 1, product->id, composite_score(product));
        index += 1;
    }
    free(pool);
}

static void run_offers(State *state, char **tokens, int count) {
    if (!require_arity(tokens, count, 2)) {
        printf("ERR ARGS\n");
        return;
    }
    Product *product = get_product(state, tokens[1]);
    if (product == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int capacity = product->offer_count + 1;
    OfferRow *rows = (OfferRow *)malloc(sizeof(OfferRow) * (size_t)capacity);
    if (rows == NULL) {
        return;
    }
    int found = collect_offers(product, rows, capacity);
    printf("RESULT %d\n", found);
    int index = 0;
    while (index < found) {
        printf("%s %lld\n", rows[index].retailer, rows[index].price);
        index += 1;
    }
    free(rows);
}

void dispatch(State *state, char **tokens, int count) {
    char line[512];
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        apply_add(state, tokens, count, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "REVIEW") == 0) {
        apply_review(state, tokens, count, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "OFFER") == 0) {
        apply_offer(state, tokens, count, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "UPDATE") == 0) {
        apply_update(state, tokens, count, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "DEL") == 0) {
        apply_delete(state, tokens, count, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "UNDO") == 0) {
        Snapshot entry;
        if (undo_action(state, &entry)) {
            printf("OK UNDO %s %s\n", entry.action, entry.id);
        } else {
            printf("ERR EMPTY\n");
        }
    } else if (strcmp(command, "SEARCH") == 0) {
        run_search(state, tokens, count);
    } else if (strcmp(command, "FILTER") == 0) {
        run_filter(state, tokens, count);
    } else if (strcmp(command, "TOP") == 0) {
        run_top(state, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        if (!require_arity(tokens, count, 2)) {
            printf("ERR ARGS\n");
            return;
        }
        stats_line(state, tokens[1], line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "OFFERS") == 0) {
        run_offers(state, tokens, count);
    } else {
        printf("ERR CMD\n");
    }
}

int run_engine(void) {
    State *state = create_state();
    if (state == NULL) {
        return 1;
    }
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(state, tokens, count);
    }
    return 0;
}

int main(void) {
    return run_engine();
}
