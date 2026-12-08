#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string initLine(i64 cash, i64 plots, i64 pens) {
    return "OK INIT cash=" + to_string(cash) + " plots=" + to_string(plots) +
           " pens=" + to_string(pens) + " tick=0 season=spring weather=cloudy";
}

}  // namespace

vector<string> engine::ops_init(Engine &eng, const map<string, string> &pairs) {
    i64 cash = lex_optional(pairs, "cash", 1000, 0, 100000);
    i64 plots = lex_optional(pairs, "plots", 4, 1, MAX_PLOTS);
    i64 pens = lex_optional(pairs, "pens", 2, 1, MAX_PENS);
    reg_reset(*eng.reg, cash, static_cast<int>(plots), static_cast<int>(pens));
    jrn_reset(*eng.log, *eng.reg);
    eng.active = true;
    return {initLine(cash, plots, pens)};
}

vector<string> engine::ops_plant(Engine &eng, const map<string, string> &pairs) {
    i64 plotId = lex_int(pairs, "plot", 1, MAX_PLOTS);
    Plot *plot = nullptr;
    if (reg_plot(*eng.reg, static_cast<int>(plotId), plot) != Status::Ok) {
        throw Fault{"ERR NO_PLOT"};
    }
    string crop = lex_word(pairs, "crop", dom_cropNames(), "ERR UNKNOWN_CROP");
    if (!plot->crop.empty()) {
        throw Fault{"ERR PLOT_BUSY"};
    }
    i64 cost = dom_crop(crop)->cost;
    if (eng.reg->cash < cost) {
        throw Fault{"ERR NO_CASH"};
    }
    eng.reg->cash -= cost;
    plot->crop = crop;
    plot->progress = 0;
    jrn_push(*eng.log, *eng.reg);
    return {"OK PLANT plot=" + to_string(plotId) + " crop=" + crop + " cost=" + to_string(cost) +
            " progress=0 tick=" + to_string(eng.reg->tick) + " cash=" + to_string(eng.reg->cash)};
}

vector<string> engine::ops_raise(Engine &eng, const map<string, string> &pairs) {
    i64 penId = lex_int(pairs, "pen", 1, MAX_PENS);
    Pen *pen = nullptr;
    if (reg_pen(*eng.reg, static_cast<int>(penId), pen) != Status::Ok) {
        throw Fault{"ERR NO_PEN"};
    }
    string animal = lex_word(pairs, "animal", dom_animalNames(), "ERR UNKNOWN_ANIMAL");
    if (!pen->animal.empty()) {
        throw Fault{"ERR PEN_BUSY"};
    }
    i64 cost = dom_animal(animal)->cost;
    if (eng.reg->cash < cost) {
        throw Fault{"ERR NO_CASH"};
    }
    eng.reg->cash -= cost;
    pen->animal = animal;
    pen->feed = 0;
    pen->produced = 0;
    pen->starved = 0;
    jrn_push(*eng.log, *eng.reg);
    return {"OK RAISE pen=" + to_string(penId) + " animal=" + animal + " cost=" + to_string(cost) +
            " tick=" + to_string(eng.reg->tick) + " cash=" + to_string(eng.reg->cash)};
}

vector<string> engine::ops_tend(Engine &eng, const map<string, string> &pairs) {
    i64 penId = lex_int(pairs, "pen", 1, MAX_PENS);
    Pen *pen = nullptr;
    if (reg_pen(*eng.reg, static_cast<int>(penId), pen) != Status::Ok) {
        throw Fault{"ERR NO_PEN"};
    }
    if (pen->animal.empty()) {
        throw Fault{"ERR PEN_EMPTY"};
    }
    i64 amount = lex_int(pairs, "amount", 1, 50);
    i64 cost = amount * FEED_UNIT_COST;
    if (eng.reg->cash < cost) {
        throw Fault{"ERR NO_CASH"};
    }
    eng.reg->cash -= cost;
    pen->feed += amount;
    jrn_push(*eng.log, *eng.reg);
    return {"OK TEND pen=" + to_string(penId) + " amount=" + to_string(amount) +
            " cost=" + to_string(cost) + " feed=" + to_string(pen->feed) +
            " cash=" + to_string(eng.reg->cash)};
}

vector<string> engine::ops_advance(Engine &eng, const map<string, string> &pairs) {
    i64 ticks = lex_optional(pairs, "ticks", 1, 1, 60);
    i64 harvested = 0;
    i64 produced = 0;
    for (i64 step = 0; step < ticks; step += 1) {
        eng.reg->tick += 1;
        i64 growth = dom_weatherStep(eng.reg->tick);
        for (Plot &plot : eng.reg->plots) {
            if (plot.crop.empty()) {
                continue;
            }
            plot.progress += growth;
            const CropSpec *crop = dom_crop(plot.crop);
            if (plot.progress >= crop->need) {
                reg_add(*eng.reg, plot.crop, crop->harvest);
                plot.crop.clear();
                plot.progress = 0;
                harvested += 1;
            }
        }
        for (Pen &pen : eng.reg->pens) {
            if (pen.animal.empty()) {
                continue;
            }
            const AnimalSpec *animal = dom_animal(pen.animal);
            if (pen.feed >= animal->consume) {
                pen.feed -= animal->consume;
                pen.produced += animal->yield;
                reg_add(*eng.reg, animal->product, animal->yield);
                produced += animal->yield;
            } else {
                pen.feed = 0;
                pen.starved += 1;
            }
        }
    }
    jrn_push(*eng.log, *eng.reg);
    return {"OK ADVANCE tick=" + to_string(eng.reg->tick) +
            " season=" + dom_season(eng.reg->tick) +
            " weather=" + dom_weather(eng.reg->tick) +
            " harvested=" + to_string(harvested) + " produced=" + to_string(produced) +
            " cash=" + to_string(eng.reg->cash)};
}

vector<string> engine::ops_sell(Engine &eng, const map<string, string> &pairs) {
    const string *raw = lex_find(pairs, "item");
    if (raw == nullptr) {
        throw Fault{"ERR MISSING_ARG"};
    }
    i64 qty = lex_int(pairs, "qty", 1, 999);
    string item;
    for (char ch : *raw) {
        if (std::isalpha(static_cast<unsigned char>(ch)) == 0) {
            throw Fault{"ERR BAD_TYPE"};
        }
        item.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    if (item.empty()) {
        throw Fault{"ERR BAD_TYPE"};
    }
    if (!dom_isItem(item)) {
        throw Fault{"ERR UNKNOWN_ITEM"};
    }
    if (!reg_take(*eng.reg, item, qty)) {
        throw Fault{"ERR NO_STOCK"};
    }
    i64 unit = dom_price(item, eng.reg->tick);
    i64 total = unit * qty;
    eng.reg->cash += total;
    jrn_push(*eng.log, *eng.reg);
    return {"OK SELL item=" + item + " qty=" + to_string(qty) + " unit=" + to_string(unit) +
            " total=" + to_string(total) + " cash=" + to_string(eng.reg->cash)};
}
