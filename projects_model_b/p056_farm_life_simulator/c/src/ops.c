#include "common.h"

bool ops_init(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault) {
    int64_t cash = 0;
    int64_t plots = 0;
    int64_t pens = 0;
    if (!lex_optional(pairs, "cash", 1000, 0, 100000, &cash, fault)) {
        return false;
    }
    if (!lex_optional(pairs, "plots", 4, 1, MAX_PLOTS, &plots, fault)) {
        return false;
    }
    if (!lex_optional(pairs, "pens", 2, 1, MAX_PENS, &pens, fault)) {
        return false;
    }
    reg_reset(eng->reg, cash, (int)plots, (int)pens);
    jrn_reset(eng->log, eng->reg);
    eng->active = true;
    out_addf(out, "OK INIT cash=%" PRId64 " plots=%" PRId64 " pens=%" PRId64
                  " tick=0 season=spring weather=cloudy", cash, plots, pens);
    return true;
}

bool ops_plant(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault) {
    int64_t plot_id = 0;
    int64_t cost = 0;
    Plot *plot = NULL;
    char crop[MAX_NAME];
    if (!lex_int(pairs, "plot", 1, MAX_PLOTS, &plot_id, fault)) {
        return false;
    }
    if (reg_plot(eng->reg, (int)plot_id, &plot) != ST_OK) {
        return fault_set(fault, "ERR NO_PLOT");
    }
    if (!lex_word(pairs, "crop", dom_crop_names(), "ERR UNKNOWN_CROP", crop, fault)) {
        return false;
    }
    if (plot->crop[0] != '\0') {
        return fault_set(fault, "ERR PLOT_BUSY");
    }
    cost = dom_crop(crop)->cost;
    if (eng->reg->cash < cost) {
        return fault_set(fault, "ERR NO_CASH");
    }
    eng->reg->cash -= cost;
    snprintf(plot->crop, MAX_NAME, "%s", crop);
    plot->progress = 0;
    jrn_push(eng->log, eng->reg);
    out_addf(out, "OK PLANT plot=%" PRId64 " crop=%s cost=%" PRId64
                  " progress=0 tick=%" PRId64 " cash=%" PRId64,
             plot_id, crop, cost, eng->reg->tick, eng->reg->cash);
    return true;
}

bool ops_raise(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault) {
    int64_t pen_id = 0;
    int64_t cost = 0;
    Pen *pen = NULL;
    char animal[MAX_NAME];
    if (!lex_int(pairs, "pen", 1, MAX_PENS, &pen_id, fault)) {
        return false;
    }
    if (reg_pen(eng->reg, (int)pen_id, &pen) != ST_OK) {
        return fault_set(fault, "ERR NO_PEN");
    }
    if (!lex_word(pairs, "animal", dom_animal_names(), "ERR UNKNOWN_ANIMAL", animal, fault)) {
        return false;
    }
    if (pen->animal[0] != '\0') {
        return fault_set(fault, "ERR PEN_BUSY");
    }
    cost = dom_animal(animal)->cost;
    if (eng->reg->cash < cost) {
        return fault_set(fault, "ERR NO_CASH");
    }
    eng->reg->cash -= cost;
    snprintf(pen->animal, MAX_NAME, "%s", animal);
    pen->feed = 0;
    pen->produced = 0;
    pen->starved = 0;
    jrn_push(eng->log, eng->reg);
    out_addf(out, "OK RAISE pen=%" PRId64 " animal=%s cost=%" PRId64
                  " tick=%" PRId64 " cash=%" PRId64,
             pen_id, animal, cost, eng->reg->tick, eng->reg->cash);
    return true;
}

bool ops_tend(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault) {
    int64_t pen_id = 0;
    int64_t amount = 0;
    int64_t cost = 0;
    Pen *pen = NULL;
    if (!lex_int(pairs, "pen", 1, MAX_PENS, &pen_id, fault)) {
        return false;
    }
    if (reg_pen(eng->reg, (int)pen_id, &pen) != ST_OK) {
        return fault_set(fault, "ERR NO_PEN");
    }
    if (pen->animal[0] == '\0') {
        return fault_set(fault, "ERR PEN_EMPTY");
    }
    if (!lex_int(pairs, "amount", 1, 50, &amount, fault)) {
        return false;
    }
    cost = amount * FEED_UNIT_COST;
    if (eng->reg->cash < cost) {
        return fault_set(fault, "ERR NO_CASH");
    }
    eng->reg->cash -= cost;
    pen->feed += amount;
    jrn_push(eng->log, eng->reg);
    out_addf(out, "OK TEND pen=%" PRId64 " amount=%" PRId64 " cost=%" PRId64
                  " feed=%" PRId64 " cash=%" PRId64,
             pen_id, amount, cost, pen->feed, eng->reg->cash);
    return true;
}

bool ops_advance(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault) {
    int64_t ticks = 0;
    int64_t harvested = 0;
    int64_t produced = 0;
    if (!lex_optional(pairs, "ticks", 1, 1, 60, &ticks, fault)) {
        return false;
    }
    for (int64_t step = 0; step < ticks; step += 1) {
        eng->reg->tick += 1;
        int64_t growth = dom_weather_step(eng->reg->tick);
        for (int slot = 0; slot < eng->reg->plot_count; slot += 1) {
            Plot *plot = &eng->reg->plots[slot];
            if (plot->crop[0] == '\0') {
                continue;
            }
            plot->progress += growth;
            const CropSpec *crop = dom_crop(plot->crop);
            if (plot->progress >= crop->need) {
                reg_add(eng->reg, plot->crop, crop->harvest);
                plot->crop[0] = '\0';
                plot->progress = 0;
                harvested += 1;
            }
        }
        for (int slot = 0; slot < eng->reg->pen_count; slot += 1) {
            Pen *pen = &eng->reg->pens[slot];
            if (pen->animal[0] == '\0') {
                continue;
            }
            const AnimalSpec *animal = dom_animal(pen->animal);
            if (pen->feed >= animal->consume) {
                pen->feed -= animal->consume;
                pen->produced += animal->yield;
                reg_add(eng->reg, animal->product, animal->yield);
                produced += animal->yield;
            } else {
                pen->feed = 0;
                pen->starved += 1;
            }
        }
    }
    jrn_push(eng->log, eng->reg);
    out_addf(out, "OK ADVANCE tick=%" PRId64 " season=%s weather=%s harvested=%" PRId64
                  " produced=%" PRId64 " cash=%" PRId64,
             eng->reg->tick, dom_season(eng->reg->tick), dom_weather(eng->reg->tick),
             harvested, produced, eng->reg->cash);
    return true;
}

bool ops_sell(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault) {
    const char *raw = lex_find(pairs, "item");
    int64_t qty = 0;
    int64_t unit = 0;
    int64_t total = 0;
    char item[MAX_NAME];
    if (raw == NULL) {
        return fault_set(fault, "ERR MISSING_ARG");
    }
    if (!lex_int(pairs, "qty", 1, 999, &qty, fault)) {
        return false;
    }
    size_t length = strlen(raw);
    if (length == 0 || length >= MAX_NAME) {
        return fault_set(fault, "ERR BAD_TYPE");
    }
    for (size_t pos = 0; pos < length; pos += 1) {
        if (isalpha((unsigned char)raw[pos]) == 0) {
            return fault_set(fault, "ERR BAD_TYPE");
        }
        item[pos] = (char)tolower((unsigned char)raw[pos]);
    }
    item[length] = '\0';
    if (!dom_is_item(item)) {
        return fault_set(fault, "ERR UNKNOWN_ITEM");
    }
    if (!reg_take(eng->reg, item, qty)) {
        return fault_set(fault, "ERR NO_STOCK");
    }
    unit = dom_price(item, eng->reg->tick);
    total = unit * qty;
    eng->reg->cash += total;
    jrn_push(eng->log, eng->reg);
    out_addf(out, "OK SELL item=%s qty=%" PRId64 " unit=%" PRId64 " total=%" PRId64
                  " cash=%" PRId64,
             item, qty, unit, total, eng->reg->cash);
    return true;
}
