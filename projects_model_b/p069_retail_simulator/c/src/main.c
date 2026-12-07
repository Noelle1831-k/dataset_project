#include "common.h"

static const char *dispatch(Engine *engine, const Command *command) {
    const char *error = NULL;
    if (strcmp(command->verb, "INIT") == 0) {
        const char *keys[] = {"capital", "reputation"};
        error = lex_require_keys(command, keys, 2);
        if (error != NULL) return error;
        int64_t capital = 0;
        int64_t reputation = 0;
        error = lex_nonnegative(lex_get(command, "capital"), &capital);
        if (error == NULL) error = lex_nonnegative(lex_get(command, "reputation"),
                                                  &reputation);
        if (error != NULL) return error;
        StoreState *state = NULL;
        StatusCode status = ops_initialize(engine, capital, reputation, &state);
        if (status != ST_OK) return st_code(status);
        printf("OK INIT capital=%" PRId64 " reputation=%" PRId64
               " tick=%" PRId64 " products=0\n",
               state->capital, state->reputation, state->tick);
        return NULL;
    }
    if (strcmp(command->verb, "OPEN") == 0) {
        const char *keys[] = {"sku", "price", "cost", "stock"};
        error = lex_require_keys(command, keys, 4);
        if (error != NULL) return error;
        char sku[SKU_MAX + 1];
        int64_t price = 0;
        int64_t cost = 0;
        int64_t stock = 0;
        error = lex_sku(lex_get(command, "sku"), sku);
        if (error == NULL) error = lex_nonnegative(lex_get(command, "price"), &price);
        if (error == NULL) error = lex_nonnegative(lex_get(command, "cost"), &cost);
        if (error == NULL) error = lex_nonnegative(lex_get(command, "stock"), &stock);
        if (error != NULL) return error;
        Product *item = NULL;
        StatusCode status = ops_open(engine, sku, price, cost, stock, &item);
        if (status != ST_OK) return st_code(status);
        printf("OK OPEN sku=%s price=%" PRId64 " cost=%" PRId64
               " stock=%" PRId64 " capital=%" PRId64 " equity=%" PRId64 "\n",
               item->sku, item->price, item->cost, item->stock,
               engine->state.capital, dom_equity(&engine->state));
        return NULL;
    }
    if (strcmp(command->verb, "UPDATE") == 0) {
        const char *keys[] = {"sku", "price", "stock"};
        error = lex_allow_only(command, keys, 3);
        if (error != NULL) return error;
        const char *sku_text = lex_get(command, "sku");
        if (sku_text == NULL) return "ERR SYNTAX";
        char sku[SKU_MAX + 1];
        error = lex_sku(sku_text, sku);
        if (error != NULL) return error;
        bool set_price = lex_has(command, "price");
        bool set_stock = lex_has(command, "stock");
        int64_t price = 0;
        int64_t stock = 0;
        if (set_price) {
            error = lex_nonnegative(lex_get(command, "price"), &price);
            if (error != NULL) return error;
        }
        if (set_stock) {
            error = lex_nonnegative(lex_get(command, "stock"), &stock);
            if (error != NULL) return error;
        }
        Product *item = NULL;
        StatusCode status =
            ops_update(engine, sku, price, set_price, stock, set_stock, &item);
        if (status != ST_OK) return st_code(status);
        printf("OK UPDATE sku=%s price=%" PRId64 " stock=%" PRId64
               " capital=%" PRId64 " equity=%" PRId64 "\n",
               item->sku, item->price, item->stock, engine->state.capital,
               dom_equity(&engine->state));
        return NULL;
    }
    if (strcmp(command->verb, "STEP") == 0) {
        const char *keys[] = {"ticks"};
        error = lex_require_keys(command, keys, 1);
        if (error != NULL) return error;
        int64_t ticks = 0;
        error = lex_nonnegative(lex_get(command, "ticks"), &ticks);
        if (error != NULL) return error;
        StepResult result;
        StatusCode status = ops_step(engine, ticks, &result);
        if (status != ST_OK) return st_code(status);
        printf("OK STEP tick=%" PRId64 " sold=%" PRId64 " revenue=%" PRId64
               " margin=%" PRId64 " stockouts=%" PRId64 " reputation=%" PRId64
               " capital=%" PRId64 "\n",
               engine->state.tick, result.sold, result.revenue, result.margin,
               result.stockouts, engine->state.reputation,
               engine->state.capital);
        return NULL;
    }
    if (strcmp(command->verb, "ROLLBACK") == 0) {
        const char *keys[] = {"steps"};
        error = lex_allow_only(command, keys, 1);
        if (error != NULL) return error;
        int64_t steps = 1;
        if (lex_has(command, "steps")) {
            error = lex_nonnegative(lex_get(command, "steps"), &steps);
            if (error != NULL) return error;
        }
        StoreState *state = NULL;
        StatusCode status = ops_rollback(engine, steps, &state);
        if (status != ST_OK) return st_code(status);
        printf("OK ROLLBACK steps=%" PRId64 " tick=%" PRId64
               " products=%d capital=%" PRId64 "\n",
               steps, state->tick, state->count, state->capital);
        return NULL;
    }
    if (strcmp(command->verb, "FILTER") == 0) {
        StatusCode status = ops_require_active(engine);
        if (status != ST_OK) return st_code(status);
        FilterCriteria criteria;
        status = srch_parse_filter(command, &criteria);
        if (status != ST_OK) return st_code(status);
        Product *rows[MAX_PRODUCTS];
        int matched = 0;
        int shown = srch_filter(&engine->state, &criteria, rows, MAX_PRODUCTS,
                                &matched);
        met_print_filter(matched, rows, shown);
        return NULL;
    }
    if (strcmp(command->verb, "REPORT") == 0) {
        StatusCode status = ops_require_active(engine);
        if (status != ST_OK) return st_code(status);
        const char *keys[] = {"top"};
        error = lex_allow_only(command, keys, 1);
        if (error != NULL) return error;
        int64_t top = 3;
        if (lex_has(command, "top")) {
            error = lex_nonnegative(lex_get(command, "top"), &top);
            if (error != NULL) return error;
        }
        if (top < 0 || top > 10) return "ERR ARG";
        Summary summary;
        Kpis kpis;
        ops_summary(engine, &summary);
        met_kpis(&engine->state, &kpis);
        Product *ranked[MAX_PRODUCTS];
        int shown = srch_top(&engine->state, top, ranked, MAX_PRODUCTS);
        met_print_report(&summary, &kpis, ranked, shown);
        return NULL;
    }
    return "ERR SYNTAX";
}

static bool blank_line(const char *line) {
    for (size_t index = 0; line[index] != '\0'; ++index) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) {
            continue;
        }
        Command command;
        const char *error = lex_parse_line(line, &command);
        if (error != NULL) {
            printf("%s\n", error);
            continue;
        }
        if (command.stop) {
            break;
        }
        if (command.verb[0] == '\0') {
            continue;
        }
        error = dispatch(&engine, &command);
        if (error != NULL) {
            printf("%s\n", error);
        }
    }
    ops_destroy(&engine);
    return 0;
}
