"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function createOperationEngine(registry, journal) {
  const engine = { active: false };

  engine.init = function init(pairs) {
    const cash = lexer.optionalInt(pairs, "cash", 1000, 0, 100000);
    const plots = lexer.optionalInt(pairs, "plots", 4, 1, domain.MAX_PLOTS);
    const pens = lexer.optionalInt(pairs, "pens", 2, 1, domain.MAX_PENS);
    registry.reset(cash, plots, pens);
    journal.reset(registry);
    engine.active = true;
    return [`OK INIT cash=${cash} plots=${plots} pens=${pens} tick=0 season=spring weather=cloudy`];
  };

  engine.plant = function plant(pairs) {
    const plotId = lexer.decodeInt(pairs.plot, 1, domain.MAX_PLOTS);
    const plot = registry.plot(plotId);
    if (plot === undefined) {
      throw new lexer.LexError("ERR NO_PLOT");
    }
    const crop = lexer.decodeWord(pairs.crop, domain.CROP_NAMES, "ERR UNKNOWN_CROP");
    if (plot.crop !== "") {
      throw new lexer.LexError("ERR PLOT_BUSY");
    }
    const cost = domain.CROP_TABLE[crop].cost;
    if (registry.cash < cost) {
      throw new lexer.LexError("ERR NO_CASH");
    }
    registry.cash -= cost;
    plot.crop = crop;
    plot.progress = 0;
    journal.push(registry);
    return [`OK PLANT plot=${plotId} crop=${crop} cost=${cost} progress=0 tick=${registry.tick} cash=${registry.cash}`];
  };

  engine.raiseAnimal = function raiseAnimal(pairs) {
    const penId = lexer.decodeInt(pairs.pen, 1, domain.MAX_PENS);
    const pen = registry.pen(penId);
    if (pen === undefined) {
      throw new lexer.LexError("ERR NO_PEN");
    }
    const animal = lexer.decodeWord(pairs.animal, domain.ANIMAL_NAMES, "ERR UNKNOWN_ANIMAL");
    if (pen.animal !== "") {
      throw new lexer.LexError("ERR PEN_BUSY");
    }
    const cost = domain.ANIMAL_TABLE[animal].cost;
    if (registry.cash < cost) {
      throw new lexer.LexError("ERR NO_CASH");
    }
    registry.cash -= cost;
    pen.animal = animal;
    pen.feed = 0;
    pen.produced = 0;
    pen.starved = 0;
    journal.push(registry);
    return [`OK RAISE pen=${penId} animal=${animal} cost=${cost} tick=${registry.tick} cash=${registry.cash}`];
  };

  engine.tend = function tend(pairs) {
    const penId = lexer.decodeInt(pairs.pen, 1, domain.MAX_PENS);
    const pen = registry.pen(penId);
    if (pen === undefined) {
      throw new lexer.LexError("ERR NO_PEN");
    }
    if (pen.animal === "") {
      throw new lexer.LexError("ERR PEN_EMPTY");
    }
    const amount = lexer.decodeInt(pairs.amount, 1, 50);
    const cost = amount * domain.FEED_UNIT_COST;
    if (registry.cash < cost) {
      throw new lexer.LexError("ERR NO_CASH");
    }
    registry.cash -= cost;
    pen.feed += amount;
    journal.push(registry);
    return [`OK TEND pen=${penId} amount=${amount} cost=${cost} feed=${pen.feed} cash=${registry.cash}`];
  };

  engine.advance = function advance(pairs) {
    const ticks = lexer.optionalInt(pairs, "ticks", 1, 1, 60);
    let harvested = 0;
    let produced = 0;
    for (let step = 0; step < ticks; step += 1) {
      registry.tick += 1;
      const growth = domain.weatherOf(registry.tick).step;
      for (const plot of registry.plots) {
        if (plot.crop === "") {
          continue;
        }
        plot.progress += growth;
        const crop = domain.CROP_TABLE[plot.crop];
        if (plot.progress >= crop.need) {
          registry.addItem(plot.crop, crop.harvest);
          plot.crop = "";
          plot.progress = 0;
          harvested += 1;
        }
      }
      for (const pen of registry.pens) {
        if (pen.animal === "") {
          continue;
        }
        const animal = domain.ANIMAL_TABLE[pen.animal];
        if (pen.feed >= animal.consume) {
          pen.feed -= animal.consume;
          pen.produced += animal.yield;
          registry.addItem(animal.product, animal.yield);
          produced += animal.yield;
        } else {
          pen.feed = 0;
          pen.starved += 1;
        }
      }
    }
    journal.push(registry);
    const season = domain.seasonOf(registry.tick);
    const weather = domain.weatherOf(registry.tick);
    return [`OK ADVANCE tick=${registry.tick} season=${season.name} weather=${weather.name} harvested=${harvested} produced=${produced} cash=${registry.cash}`];
  };

  engine.sell = function sell(pairs) {
    if (pairs.item === undefined) {
      throw new lexer.LexError("ERR MISSING_ARG");
    }
    const qty = lexer.decodeInt(pairs.qty, 1, 999);
    const item = pairs.item.toLowerCase();
    if (!/^[a-z]+$/.test(item)) {
      throw new lexer.LexError("ERR BAD_TYPE");
    }
    if (domain.itemBasePrice(item) === undefined) {
      throw new lexer.LexError("ERR UNKNOWN_ITEM");
    }
    if (!registry.takeItem(item, qty)) {
      throw new lexer.LexError("ERR NO_STOCK");
    }
    const unit = domain.unitPrice(item, registry.tick);
    const total = unit * qty;
    registry.cash += total;
    journal.push(registry);
    return [`OK SELL item=${item} qty=${qty} unit=${unit} total=${total} cash=${registry.cash}`];
  };

  return engine;
}

module.exports = { createOperationEngine };
