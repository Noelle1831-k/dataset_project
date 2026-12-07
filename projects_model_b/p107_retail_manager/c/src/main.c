#include "common.h"

static const char *arg_value(const ParsedCommand *command, const char *key) {
    int index = 0;
    while (index < command->arg_count) {
        if (strcmp(command->args[index].key, key) == 0) {
            return command->args[index].value;
        }
        index += 1;
    }
    return NULL;
}

static bool command_known(const char *name) {
    return strcmp(name, "STOCK") == 0 || strcmp(name, "TICK") == 0 ||
           strcmp(name, "FILTER") == 0 || strcmp(name, "ROLLBACK") == 0 ||
           strcmp(name, "REPORT") == 0;
}

static StatusCode dispatch(Engine *engine, const ParsedCommand *command, char lines[][MAX_LINE], int *line_count, bool *stop) {
    *line_count = 0;
    *stop = false;
    if (strcmp(command->name, "EXIT") == 0) {
        if (lex_validate(command, NULL, 0, NULL, 0) != ST_OK) return ST_BAD_ARG;
        snprintf(lines[0], MAX_LINE, "BYE");
        *line_count = 1;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command->name, "INIT") == 0) {
        const char *required[] = {"cash", "capacity", "staff"};
        int64_t cash = 0;
        int64_t capacity = 0;
        int64_t staff = 0;
        if (lex_validate(command, required, 3, NULL, 0) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "cash", 0, MAX_CASH, &cash) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "capacity", 1, MAX_CAPACITY, &capacity) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "staff", 0, MAX_STAFF, &staff) != ST_OK) return ST_BAD_ARG;
        StatusCode status = ops_init(engine, cash, capacity, staff, lines[0]);
        if (status == ST_OK) *line_count = 1;
        return status;
    }
    if (!command_known(command->name)) return ST_SYNTAX;
    if (!engine->state.ready) return ST_STATE;
    if (strcmp(command->name, "STOCK") == 0) {
        const char *required[] = {"sku", "qty", "cost", "price"};
        int64_t qty = 0;
        int64_t cost = 0;
        int64_t price = 0;
        if (lex_validate(command, required, 4, NULL, 0) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "qty", 1, 10000, &qty) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "cost", 0, MAX_UNIT_VALUE, &cost) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "price", 1, MAX_UNIT_VALUE, &price) != ST_OK) return ST_BAD_ARG;
        StatusCode status = ops_stock(engine, arg_value(command, "sku"), qty, cost, price, lines[0]);
        if (status == ST_OK) *line_count = 1;
        return status;
    }
    if (strcmp(command->name, "TICK") == 0) {
        const char *required[] = {"demand", "staff", "marketing"};
        int64_t demand = 0;
        int64_t staff = 0;
        int64_t marketing = 0;
        if (lex_validate(command, required, 3, NULL, 0) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "demand", 0, MAX_DEMAND, &demand) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "staff", 0, MAX_STAFF, &staff) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "marketing", 0, MAX_MARKETING, &marketing) != ST_OK) return ST_BAD_ARG;
        return ops_tick(engine, demand, staff, marketing, lines, line_count);
    }
    if (strcmp(command->name, "FILTER") == 0) {
        const char *optional[] = {"min_price", "max_price", "sort", "order", "limit"};
        const char *sorts[] = {"price", "stock", "sold", "sku"};
        const char *orders[] = {"asc", "desc"};
        const char *sort_key = NULL;
        const char *order = NULL;
        int64_t minimum = 0;
        int64_t maximum = 0;
        int64_t limit = 0;
        int64_t count = 0;
        int shown = 0;
        SearchRow rows[MAX_PRODUCTS];
        if (lex_validate(command, NULL, 0, optional, 5) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_optional_int(command, "min_price", 0, 0, MAX_UNIT_VALUE, &minimum) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_optional_int(command, "max_price", MAX_UNIT_VALUE, 0, MAX_UNIT_VALUE, &maximum) != ST_OK) return ST_BAD_ARG;
        if (minimum > maximum) return ST_RANGE;
        if (lex_decode_choice(command, "sort", sorts, 4, "sku", &sort_key) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_choice(command, "order", orders, 2, "asc", &order) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_optional_int(command, "limit", 10, 1, 50, &limit) != ST_OK) return ST_BAD_ARG;
        srch_scan(&engine->state, minimum, maximum, sort_key, order, limit, rows, &count, &shown);
        met_render_filter(rows, shown, count, lines, line_count);
        return ST_OK;
    }
    if (strcmp(command->name, "ROLLBACK") == 0) {
        const char *required[] = {"steps"};
        int64_t steps = 0;
        if (lex_validate(command, required, 1, NULL, 0) != ST_OK) return ST_BAD_ARG;
        if (lex_decode_int(command, "steps", 1, 1000, &steps) != ST_OK) return ST_BAD_ARG;
        StatusCode status = ops_rollback(engine, steps, lines[0]);
        if (status == ST_OK) *line_count = 1;
        return status;
    }
    if (lex_validate(command, NULL, 0, NULL, 0) != ST_OK) return ST_BAD_ARG;
    met_render_report(&engine->state, lines[0]);
    *line_count = 1;
    return ST_OK;
}

int main(void) {
    Engine engine;
    char input[MAX_LINE];
    memset(&engine, 0, sizeof(engine));
    engine.journal.cursor = -1;
    while (fgets(input, sizeof(input), stdin) != NULL) {
        if (strspn(input, " \t\r\n") == strlen(input)) {
            continue;
        }
        ParsedCommand command;
        StatusCode status = lex_parse(input, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_text(status));
            continue;
        }
        char lines[MAX_OUT_LINES][MAX_LINE];
        int line_count = 0;
        bool stop = false;
        status = dispatch(&engine, &command, lines, &line_count, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_text(status));
            continue;
        }
        int index = 0;
        while (index < line_count) {
            printf("%s\n", lines[index]);
            index += 1;
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
