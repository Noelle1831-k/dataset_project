#include "common.h"

static StatusCode ops_count(const Tokens *args, int64_t *count) {
    Pairs pairs;
    const char *value;
    const char *keys[] = {"n"};
    StatusCode status;
    if (args->n == 1 && strchr(args->items[0], '=') == NULL) {
        return lex_parse_i64(args->items[0], count);
    }
    status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    status = lex_only_keys(&pairs, keys, 1);
    if (status != ST_OK) return status;
    value = lex_value(&pairs, "n");
    if (value == NULL) return ST_SYNTAX;
    return lex_parse_i64(value, count);
}

static void ops_record_prefixed(Game *game, const char *prefix, const Tokens *args) {
    Tokens event;
    int index;
    event.n = 0;
    strcpy(event.items[event.n++], prefix);
    for (index = 0; index < args->n && event.n < MAX_TOKENS; ++index) {
        strcpy(event.items[event.n++], args->items[index]);
    }
    (void)jrn_record(&game->jr, &event);
}

static StatusCode ops_init(Game *game, const Tokens *tokens, char *out, size_t cap) {
    Pairs pairs;
    const char *keys[] = {"budget", "seats"};
    int64_t budget, seats;
    StatusCode status;
    status = lex_parse_pairs(tokens, &pairs);
    if (status != ST_OK) return status;
    status = lex_only_keys(&pairs, keys, 2);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "budget", 0, 10000000, &budget);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "seats", 1, 100, &seats);
    if (status != ST_OK) return status;
    dom_reset(game, budget, seats);
    jrn_start(&game->jr, budget, seats);
    snprintf(out, cap, "OK INIT budget=%" PRId64 " seats=%" PRId64, budget, seats);
    return ST_OK;
}

static StatusCode ops_staff(Game *game, const Tokens *tokens, bool record, char *out, size_t cap) {
    Tokens args;
    Pairs pairs;
    char action[TOKEN_LEN];
    const char *id;
    int64_t skill = 0, wage = 0;
    StatusCode status;
    const char *remove_keys[] = {"id"};
    const char *add_keys[] = {"id", "skill", "wage"};
    if (!game->initialized) return ST_NO_INIT;
    if (tokens->n < 1) return ST_SYNTAX;
    status = lex_slice(tokens, 1, &args);
    if (status != ST_OK) return status;
    status = lex_parse_pairs(&args, &pairs);
    if (status != ST_OK) return status;
    strcpy(action, tokens->items[0]);
    lex_upper(action);
    if (strcmp(action, "REMOVE") == 0) {
        status = lex_only_keys(&pairs, remove_keys, 1);
        if (status != ST_OK) return status;
        id = lex_value(&pairs, "id");
        status = reg_remove_staff(&game->reg, id);
        if (status != ST_OK) return status;
        if (record) ops_record_prefixed(game, "STAFF", tokens);
        snprintf(out, cap, "OK STAFF_REMOVE id=%s total=%d", id, game->reg.staff_n);
        return ST_OK;
    }
    if (strcmp(action, "ADD") != 0) return ST_BAD_ARG;
    status = lex_only_keys(&pairs, add_keys, 3);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "skill", 0, 100, &skill);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "wage", 0, 1000, &wage);
    if (status != ST_OK) return status;
    id = lex_value(&pairs, "id");
    status = reg_add_staff(&game->reg, id, skill, wage);
    if (status != ST_OK) return status;
    if (record) ops_record_prefixed(game, "STAFF", tokens);
    snprintf(out, cap, "OK STAFF_ADD id=%s total=%d", id, game->reg.staff_n);
    return ST_OK;
}

static StatusCode ops_menu(Game *game, const Tokens *tokens, bool record, char *out, size_t cap) {
    Tokens args;
    Pairs pairs;
    char action[TOKEN_LEN];
    const char *id;
    int64_t price = 0, cost = 0, quality = 0;
    StatusCode status;
    const char *remove_keys[] = {"id"};
    const char *add_keys[] = {"id", "price", "cost", "quality"};
    if (!game->initialized) return ST_NO_INIT;
    if (tokens->n < 1) return ST_SYNTAX;
    status = lex_slice(tokens, 1, &args);
    if (status != ST_OK) return status;
    status = lex_parse_pairs(&args, &pairs);
    if (status != ST_OK) return status;
    strcpy(action, tokens->items[0]);
    lex_upper(action);
    if (strcmp(action, "REMOVE") == 0) {
        status = lex_only_keys(&pairs, remove_keys, 1);
        if (status != ST_OK) return status;
        id = lex_value(&pairs, "id");
        status = reg_remove_menu(&game->reg, id);
        if (status != ST_OK) return status;
        if (record) ops_record_prefixed(game, "MENU", tokens);
        snprintf(out, cap, "OK MENU_REMOVE id=%s total=%d", id, game->reg.menu_n);
        return ST_OK;
    }
    if (strcmp(action, "ADD") != 0) return ST_BAD_ARG;
    status = lex_only_keys(&pairs, add_keys, 4);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "price", 1, 1000, &price);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "cost", 0, 1000, &cost);
    if (status != ST_OK) return status;
    status = lex_bounded(&pairs, "quality", 0, 100, &quality);
    if (status != ST_OK) return status;
    id = lex_value(&pairs, "id");
    status = reg_add_menu(&game->reg, id, price, cost, quality);
    if (status != ST_OK) return status;
    if (record) ops_record_prefixed(game, "MENU", tokens);
    snprintf(out, cap, "OK MENU_ADD id=%s total=%d", id, game->reg.menu_n);
    return ST_OK;
}

static StatusCode ops_step(Game *game, const Tokens *tokens, bool record, char *out, size_t cap) {
    int64_t count, offset, stamp, demand, capacity, served, quality, wages, sales, food;
    StatusCode status;
    if (!game->initialized) return ST_NO_INIT;
    status = ops_count(tokens, &count);
    if (status != ST_OK) return status;
    if (count < 1 || count > 30) return ST_RANGE;
    if (game->reg.staff_n == 0 || game->reg.menu_n == 0) return ST_EMPTY;
    for (offset = 0; offset < count; ++offset) {
        int index, slot;
        stamp = game->tick + offset + 1;
        demand = 10 + game->reputation / 50 + (stamp * 7) % 13;
        capacity = game->seats + reg_skill_total(&game->reg) / 25;
        served = demand < capacity ? demand : capacity;
        quality = 0;
        for (index = 0; index < game->reg.menu_n; ++index) quality += game->reg.menu[index].quality;
        quality /= game->reg.menu_n;
        wages = reg_wages(&game->reg);
        sales = 0;
        food = 0;
        for (slot = 0; slot < served; ++slot) {
            int which = (int)((stamp + slot) % game->reg.menu_n);
            MenuItem *dish = &game->reg.menu[which];
            dish->sold += 1;
            dish->revenue += dish->price;
            dish->food_cost += dish->cost;
            sales += dish->price;
            food += dish->cost;
        }
        game->revenue += sales;
        game->cost += food + wages;
        game->budget += sales - food - wages;
        game->served += served;
        game->turned += demand - served;
        if (quality >= 75) game->reputation += 3;
        else if (quality >= 50) game->reputation += 1;
        else game->reputation -= 2;
        if (demand - served > capacity / 2) game->reputation -= 1;
        game->reputation = dom_clamp_rep(game->reputation);
        game->tick = stamp;
    }
    if (record) ops_record_prefixed(game, "STEP", tokens);
    snprintf(out, cap, "OK STEP tick=%" PRId64 " served=%" PRId64 " turned=%" PRId64
             " budget=%" PRId64 " reputation=%" PRId64,
             game->tick, game->served, game->turned, game->budget, game->reputation);
    return ST_OK;
}

static void ops_restore(Game *game) {
    int index;
    int64_t budget, seats;
    Journal saved;
    char ignored[256];
    if (jrn_baseline(&game->jr, &budget, &seats) != ST_OK) return;
    saved = game->jr;
    dom_reset(game, budget, seats);
    game->jr = saved;
    for (index = 0; index < game->jr.n; ++index) {
        Tokens event;
        if (lex_tokenize(game->jr.events[index], &event) == ST_OK) {
            (void)ops_handle(game, &event, false, ignored, sizeof(ignored));
        }
    }
}

StatusCode ops_rollback(Game *game, const Tokens *args, char *out, size_t cap) {
    int64_t count, remaining;
    StatusCode status;
    if (!game->initialized) return ST_NO_INIT;
    status = ops_count(args, &count);
    if (status != ST_OK) return status;
    status = jrn_rollback(&game->jr, count, &remaining);
    if (status != ST_OK) return status;
    ops_restore(game);
    snprintf(out, cap, "OK ROLLBACK n=%" PRId64 " events=%" PRId64 " tick=%" PRId64,
             count, remaining, game->tick);
    return ST_OK;
}

StatusCode ops_handle(Game *game, const Tokens *tokens, bool record, char *out, size_t cap) {
    char command[TOKEN_LEN];
    Tokens args;
    StatusCode status;
    if (tokens->n == 0) return ST_SYNTAX;
    strcpy(command, tokens->items[0]);
    lex_upper(command);
    status = lex_slice(tokens, 1, &args);
    if (status != ST_OK) return status;
    if (strcmp(command, "INIT") == 0) return ops_init(game, &args, out, cap);
    if (strcmp(command, "STAFF") == 0) return ops_staff(game, &args, record, out, cap);
    if (strcmp(command, "MENU") == 0) return ops_menu(game, &args, record, out, cap);
    if (strcmp(command, "STEP") == 0) return ops_step(game, &args, record, out, cap);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(game, &args, out, cap);
    return ST_SYNTAX;
}
