#include "common.h"

static void print_item(const char *prefix, const DomItem *item) {
    printf("%s sku=%s stock=%" PRId64 " cost=%" PRId64 " price=%" PRId64
           " reorder=%" PRId64 " value=%" PRId64 " status=%s\n",
           prefix, item->sku, item->stock, item->unit_cost, item->price,
           item->reorder, dom_value(item), dom_stock_status(item));
}

static void print_sku_detail(const DomItem *item) {
    printf("SKU sku=%s stock=%" PRId64 " cost=%" PRId64 " price=%" PRId64
           " reorder=%" PRId64 " value=%" PRId64 " status=%s received=%"
           PRId64 " sold=%" PRId64 " stockouts=%" PRId64
           " service_bps=%" PRId64 "\n",
           item->sku, item->stock, item->unit_cost, item->price, item->reorder,
           dom_value(item), dom_stock_status(item), item->received, item->sold,
           item->stockouts, met_service_score(item));
}

static StatusCode command_init(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"capacity", "budget"};
    const char *required[] = {"capacity", "budget"};
    int64_t capacity;
    int64_t budget;
    StatusCode status = lex_validate(request, allowed, 2, required, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "capacity"), 0, MAX_UNITS, &capacity);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "budget"), 0, MAX_MONEY, &budget);
    if (status != ST_OK) {
        return status;
    }
    eng_reset(engine, capacity, budget);
    printf("OK INIT capacity=%" PRId64 " budget=%" PRId64 "\n", capacity, budget);
    return ST_OK;
}

static StatusCode command_add(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"sku", "price", "cost", "reorder"};
    const char *required[] = {"sku", "price", "cost", "reorder"};
    int64_t price;
    int64_t cost;
    int64_t reorder;
    DomItem *item = NULL;
    StatusCode status = lex_validate(request, allowed, 4, required, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "price"), 0, MAX_MONEY, &price);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "cost"), 0, MAX_MONEY, &cost);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "reorder"), 0, MAX_UNITS, &reorder);
    if (status != ST_OK) {
        return status;
    }
    status = eng_add(engine, lex_get(request, "sku"), price, cost, reorder);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, lex_get(request, "sku"), &item);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ADD sku=%s price=%" PRId64 " cost=%" PRId64 " reorder=%" PRId64 "\n",
           item->sku, item->price, item->unit_cost, item->reorder);
    return ST_OK;
}

StatusCode command_receive(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"sku", "qty", "unit_cost"};
    const char *required[] = {"sku", "qty"};
    int64_t qty;
    int64_t unit_cost = 0;
    bool has_cost;
    DomItem *item = NULL;
    StatusCode status = lex_validate(request, allowed, 3, required, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "qty"), 1, MAX_UNITS, &qty);
    if (status != ST_OK) {
        return status;
    }
    has_cost = lex_has(request, "unit_cost");
    if (has_cost) {
        status = lex_parse_int(lex_get(request, "unit_cost"), 0, MAX_MONEY,
                               &unit_cost);
        if (status != ST_OK) {
            return status;
        }
    }
    status = eng_receive(engine, lex_get(request, "sku"), qty, has_cost, unit_cost);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, lex_get(request, "sku"), &item);
    if (status != ST_OK) {
        return status;
    }
    printf("OK RECEIVE sku=%s qty=%" PRId64 " stock=%" PRId64
           " unit_cost=%" PRId64 " cash=%" PRId64 "\n",
           item->sku, qty, item->stock, item->unit_cost, engine->state.cash);
    return ST_OK;
}

StatusCode command_sell(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"sku", "qty", "price"};
    const char *required[] = {"sku", "qty"};
    int64_t qty;
    int64_t price = 0;
    bool has_price;
    DomItem *item = NULL;
    SellOutcome outcome;
    StatusCode status = lex_validate(request, allowed, 3, required, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "qty"), 1, MAX_UNITS, &qty);
    if (status != ST_OK) {
        return status;
    }
    has_price = lex_has(request, "price");
    if (has_price) {
        status = lex_parse_int(lex_get(request, "price"), 0, MAX_MONEY, &price);
        if (status != ST_OK) {
            return status;
        }
    }
    status = eng_sell(engine, lex_get(request, "sku"), qty, has_price, price,
                      &outcome);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, lex_get(request, "sku"), &item);
    if (status != ST_OK) {
        return status;
    }
    printf("OK SELL sku=%s qty=%" PRId64 " sold=%" PRId64 " stock=%" PRId64
           " revenue=%" PRId64 " stockout=%" PRId64 "\n",
           item->sku, qty, outcome.filled, item->stock, outcome.earned,
           outcome.shortfall);
    return ST_OK;
}

StatusCode command_filter(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"min_stock", "max_stock", "sort", "top"};
    int64_t low = 0;
    int64_t high = MAX_UNITS;
    int64_t top = 1000;
    const char *sort_key = "sku";
    ItemList list;
    size_t index;
    StatusCode status = lex_validate(request, allowed, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(request, "min_stock")) {
        status = lex_parse_int(lex_get(request, "min_stock"), 0, MAX_UNITS, &low);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(request, "max_stock")) {
        status = lex_parse_int(lex_get(request, "max_stock"), 0, MAX_UNITS, &high);
        if (status != ST_OK) {
            return status;
        }
    }
    if (low > high) {
        return ST_RANGE;
    }
    if (lex_has(request, "sort")) {
        sort_key = lex_get(request, "sort");
    }
    if (strcmp(sort_key, "stock") != 0 && strcmp(sort_key, "value") != 0 &&
        strcmp(sort_key, "sku") != 0) {
        return ST_BAD_ARG;
    }
    if (lex_has(request, "top")) {
        status = lex_parse_int(lex_get(request, "top"), 1, 1000, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    status = eng_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    status = srch_filter(&engine->registry, low, high, sort_key, (size_t)top, &list);
    if (status != ST_OK) {
        return status;
    }
    printf("OK FILTER count=%zu\n", list.count);
    for (index = 0; index < list.count; ++index) {
        print_item("ITEM", &list.items[index]);
    }
    srch_free_items(&list);
    return ST_OK;
}

StatusCode command_report(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"sku", "top"};
    Summary summary;
    char buffer[1024];
    DomItem *item = NULL;
    RankList list;
    bool has_ranks = false;
    size_t index;
    StatusCode status = lex_validate(request, allowed, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(request, "sku") && lex_has(request, "top")) {
        return ST_BAD_ARG;
    }
    list.rows = NULL;
    list.count = 0;
    status = eng_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(request, "sku")) {
        status = reg_get(&engine->registry, lex_get(request, "sku"), &item);
        if (status != ST_OK) {
            return status;
        }
    } else if (lex_has(request, "top")) {
        int64_t top = 0;
        status = lex_parse_int(lex_get(request, "top"), 1, 1000, &top);
        if (status != ST_OK) {
            return status;
        }
        status = srch_leaderboard(&engine->registry, (size_t)top, &list);
        if (status != ST_OK) {
            return status;
        }
        has_ranks = true;
    }
    status = met_evaluate(&engine->registry, &engine->state, &summary);
    if (status != ST_OK) {
        if (has_ranks) {
            srch_free_ranks(&list);
        }
        return status;
    }
    met_report_line(&summary, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    if (item != NULL) {
        print_sku_detail(item);
    } else if (has_ranks) {
        for (index = 0; index < list.count; ++index) {
            const DomItem *row_item = list.rows[index].item;
            printf("RANK rank=%zu sku=%s score=%" PRId64 " sold=%" PRId64
                   " received=%" PRId64 " stock=%" PRId64 "\n",
                   index + 1, row_item->sku, list.rows[index].score,
                   row_item->sold, row_item->received, row_item->stock);
        }
        srch_free_ranks(&list);
    }
    return ST_OK;
}

StatusCode command_rollback(Engine *engine, const LexRequest *request) {
    const char *allowed[] = {"steps"};
    const char *required[] = {"steps"};
    int64_t steps;
    size_t remaining = 0;
    StatusCode status = lex_validate(request, allowed, 1, required, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(request, "steps"), 1, 100000, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = eng_rollback(engine, steps, &remaining);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%" PRId64 " remaining=%zu\n", steps, remaining);
    return ST_OK;
}

static StatusCode dispatch(Engine *engine, const LexRequest *request, bool *stop) {
    *stop = false;
    if (strcmp(request->command, "EXIT") == 0 ||
        strcmp(request->command, "QUIT") == 0) {
        StatusCode status = lex_validate(request, NULL, 0, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(request->command, "INIT") == 0) {
        return command_init(engine, request);
    }
    if (strcmp(request->command, "ADD") == 0) {
        return command_add(engine, request);
    }
    if (strcmp(request->command, "RECEIVE") == 0) {
        return command_receive(engine, request);
    }
    if (strcmp(request->command, "SELL") == 0) {
        return command_sell(engine, request);
    }
    if (strcmp(request->command, "FILTER") == 0) {
        return command_filter(engine, request);
    }
    if (strcmp(request->command, "ROLLBACK") == 0) {
        return command_rollback(engine, request);
    }
    if (strcmp(request->command, "REPORT") == 0) {
        return command_report(engine, request);
    }
    return ST_COMMAND;
}

int main(void) {
    Engine engine;
    char line[1024];
    eng_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexRequest request;
        bool stop = false;
        StatusCode status = lex_parse_line(line, &request);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        status = dispatch(&engine, &request, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        if (stop) {
            eng_free(&engine);
            return 0;
        }
    }
    eng_free(&engine);
    return 0;
}
