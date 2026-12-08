#include "common.h"

static StatusCode require_ready(const Registry *reg)
{
    return reg->initialized ? ST_OK : ST_STATE;
}

StatusCode ops_init(Registry *reg, Journal *journal, const ParsedLine *line)
{
    const char *allowed[] = {"budget", "capacity", "weather", "competition"};
    const char *required[] = {"budget", "capacity", "weather", "competition"};
    int64_t budget;
    int64_t capacity;
    int64_t weather;
    int64_t competition;
    StatusCode status;
    status = lex_reject(line, allowed, 4);
    if (status != ST_OK) return status;
    status = lex_require(line, required, 4);
    if (status != ST_OK) return status;
    if (lex_int(line, "budget", 0, 1000000000LL, &budget) != ST_OK) return ST_BAD_ARG;
    if (lex_int(line, "capacity", 1, 1000000LL, &capacity) != ST_OK) return ST_BAD_ARG;
    if (lex_int(line, "weather", 0, 100, &weather) != ST_OK) return ST_BAD_ARG;
    if (lex_int(line, "competition", 0, 100, &competition) != ST_OK) return ST_BAD_ARG;
    reg_reset(reg, budget, capacity, weather, competition);
    jrn_reset(journal);
    {
        char detail[80];
        snprintf(detail, sizeof(detail), "capacity=%" PRId64, capacity);
        jrn_record(journal, "INIT", detail);
    }
    printf("OK INIT budget=%" PRId64 " capacity=%" PRId64 " weather=%" PRId64
           " competition=%" PRId64 "\n", budget, capacity, weather, competition);
    return ST_OK;
}

StatusCode ops_book(Registry *reg, Journal *journal, const ParsedLine *line)
{
    const char *allowed[] = {"id", "name", "genre", "fee", "draw"};
    const char *required[] = {"id", "name", "genre", "fee", "draw"};
    int64_t fee;
    int64_t draw;
    Artist artist;
    StatusCode status = require_ready(reg);
    if (status != ST_OK) return status;
    status = lex_reject(line, allowed, 5);
    if (status != ST_OK) return status;
    status = lex_require(line, required, 5);
    if (status != ST_OK) return status;
    if (lex_int(line, "fee", 0, 1000000000LL, &fee) != ST_OK) return ST_BAD_ARG;
    if (lex_int(line, "draw", 0, 10000000LL, &draw) != ST_OK) return ST_BAD_ARG;
    status = dom_make_artist(lex_get(line, "id"), lex_get(line, "name"),
                             lex_get(line, "genre"), fee, draw, &artist);
    if (status != ST_OK) return status;
    if (reg_find(reg, artist.id) != NULL) return ST_DUPLICATE;
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    status = reg_add(reg, &artist);
    if (status != ST_OK) return status;
    {
        char detail[80];
        snprintf(detail, sizeof(detail), "id=%s", artist.id);
        jrn_record(journal, "BOOK", detail);
    }
    printf("OK BOOK id=%s lineup=%d\n", artist.id, reg->count);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *line)
{
    const char *allowed[] = {"id", "fee", "draw", "status"};
    Artist *artist;
    int64_t fee;
    int64_t draw;
    bool active;
    bool changed = false;
    StatusCode status = require_ready(reg);
    if (status != ST_OK) return status;
    status = lex_reject(line, allowed, 4);
    if (status != ST_OK) return status;
    if (lex_get(line, "id") == NULL) return ST_BAD_ARG;
    artist = reg_find_mut(reg, lex_get(line, "id"));
    if (artist == NULL) return ST_NOT_FOUND;
    fee = artist->fee;
    draw = artist->draw;
    active = artist->active;
    if (lex_get(line, "fee") != NULL) {
        if (lex_int(line, "fee", 0, 1000000000LL, &fee) != ST_OK) return ST_BAD_ARG;
        changed = true;
    }
    if (lex_get(line, "draw") != NULL) {
        if (lex_int(line, "draw", 0, 10000000LL, &draw) != ST_OK) return ST_BAD_ARG;
        changed = true;
    }
    if (lex_get(line, "status") != NULL) {
        if (!dom_parse_status(lex_get(line, "status"), &active)) return ST_BAD_ARG;
        changed = true;
    }
    if (!changed) return ST_BAD_ARG;
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    artist->fee = fee;
    artist->draw = draw;
    artist->active = active;
    {
        char detail[80];
        snprintf(detail, sizeof(detail), "id=%s", artist->id);
        jrn_record(journal, "UPDATE", detail);
    }
    printf("OK UPDATE id=%s fee=%" PRId64 " draw=%" PRId64 " status=%s\n",
           artist->id, artist->fee, artist->draw, artist->active ? "active" : "inactive");
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *line)
{
    const char *allowed[] = {"id"};
    const char *id;
    StatusCode status = require_ready(reg);
    if (status != ST_OK) return status;
    status = lex_reject(line, allowed, 1);
    if (status != ST_OK) return status;
    id = lex_get(line, "id");
    if (id == NULL) return ST_BAD_ARG;
    if (reg_find(reg, id) == NULL) return ST_NOT_FOUND;
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    reg_remove(reg, id);
    {
        char detail[80];
        snprintf(detail, sizeof(detail), "id=%s", id);
        jrn_record(journal, "REMOVE", detail);
    }
    printf("OK REMOVE id=%s lineup=%d\n", id, reg->count);
    return ST_OK;
}

StatusCode ops_run(Registry *reg, Journal *journal, const ParsedLine *line)
{
    const char *allowed[] = {"tickets", "price", "promo"};
    const char *required[] = {"tickets", "price", "promo"};
    int64_t tickets;
    int64_t price;
    int64_t promo;
    int64_t factor;
    int64_t demand;
    int64_t attendance;
    int64_t revenue;
    int64_t cost;
    int64_t profit;
    int64_t ratio;
    int64_t satisfaction;
    const char *alert;
    StatusCode status = require_ready(reg);
    if (status != ST_OK) return status;
    status = lex_reject(line, allowed, 3);
    if (status != ST_OK) return status;
    status = lex_require(line, required, 3);
    if (status != ST_OK) return status;
    if (lex_int(line, "tickets", 0, 1000000LL, &tickets) != ST_OK) return ST_BAD_ARG;
    if (lex_int(line, "price", 0, 1000, &price) != ST_OK) return ST_BAD_ARG;
    if (lex_int(line, "promo", 0, 1000000LL, &promo) != ST_OK) return ST_BAD_ARG;
    if (reg_active_count(reg) == 0) return ST_EMPTY;
    status = jrn_capture(journal, reg);
    if (status != ST_OK) return status;
    factor = 100 + reg->weather - reg->competition;
    demand = (reg_sum_active(reg, false) * factor) / 100 + promo * 5;
    attendance = reg->capacity;
    if (tickets < attendance) attendance = tickets;
    if (demand < attendance) attendance = demand;
    revenue = attendance * price;
    cost = reg_sum_active(reg, true) + promo * 3 + attendance * 2;
    profit = revenue - cost;
    reg->budget += profit;
    reg->total_revenue += revenue;
    reg->total_cost += cost;
    reg->day += 1;
    reg->last_attendance = attendance;
    ratio = (attendance * 100) / reg->capacity;
    satisfaction = 40 + reg->weather / 2 - reg->competition / 3;
    satisfaction += (reg_genre_count(reg) * 6 < 30 ? reg_genre_count(reg) * 6 : 30);
    satisfaction += (ratio / 5 < 20 ? ratio / 5 : 20);
    satisfaction = dom_clamp(satisfaction, 0, 100);
    reg->last_satisfaction = satisfaction;
    alert = "none";
    if (reg->budget < 0) alert = "bankrupt";
    else if (satisfaction < 40) alert = "risk";
    else if (attendance == reg->capacity) alert = "soldout";
    else if (reg->competition >= 70) alert = "competition";
    {
        char detail[80];
        snprintf(detail, sizeof(detail), "day=%" PRId64, reg->day);
        jrn_record(journal, "RUN", detail);
    }
    printf("OK RUN day=%" PRId64 " attendance=%" PRId64 " revenue=%" PRId64
           " cost=%" PRId64 " profit=%" PRId64 " budget=%" PRId64
           " satisfaction=%" PRId64 " alert=%s\n",
           reg->day, attendance, revenue, cost, profit, reg->budget, satisfaction, alert);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line)
{
    const char *allowed[] = {"steps"};
    int64_t steps;
    StatusCode status = require_ready(reg);
    if (status != ST_OK) return status;
    status = lex_reject(line, allowed, 1);
    if (status != ST_OK) return status;
    if (lex_int(line, "steps", 1, 1024, &steps) != ST_OK) return ST_BAD_ARG;
    status = jrn_rollback(journal, reg, steps);
    if (status != ST_OK) return status;
    {
        char detail[80];
        snprintf(detail, sizeof(detail), "steps=%" PRId64, steps);
        jrn_record(journal, "ROLLBACK", detail);
    }
    printf("OK ROLLBACK steps=%" PRId64 " day=%" PRId64 " lineup=%d budget=%" PRId64 "\n",
           steps, reg->day, reg->count, reg->budget);
    return ST_OK;
}
