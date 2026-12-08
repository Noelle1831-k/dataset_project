"use strict";

const domain = require("./domain");

function createRegistry() {
  const registry = {};

  registry.reset = function reset(cash, plotCount, penCount) {
    registry.tick = 0;
    registry.cash = cash;
    registry.plotCount = plotCount;
    registry.penCount = penCount;
    registry.plots = [];
    registry.pens = [];
    registry.inventory = {};
    for (let index = 1; index <= plotCount; index += 1) {
      registry.plots.push(domain.newPlot(index));
    }
    for (let index = 1; index <= penCount; index += 1) {
      registry.pens.push(domain.newPen(index));
    }
  };

  registry.plot = function plot(id) {
    if (id < 1 || id > registry.plotCount) {
      return undefined;
    }
    return registry.plots[id - 1];
  };

  registry.pen = function pen(id) {
    if (id < 1 || id > registry.penCount) {
      return undefined;
    }
    return registry.pens[id - 1];
  };

  registry.addItem = function addItem(item, qty) {
    registry.inventory[item] = (registry.inventory[item] || 0) + qty;
  };

  registry.takeItem = function takeItem(item, qty) {
    const have = registry.inventory[item] || 0;
    if (have < qty) {
      return false;
    }
    if (have === qty) {
      delete registry.inventory[item];
    } else {
      registry.inventory[item] = have - qty;
    }
    return true;
  };

  registry.stock = function stock(item) {
    return registry.inventory[item] || 0;
  };

  registry.planted = function planted() {
    return registry.plots.filter((plot) => plot.crop !== "");
  };

  registry.stocked = function stocked() {
    return registry.pens.filter((pen) => pen.animal !== "");
  };

  registry.producedTotal = function producedTotal() {
    let total = 0;
    for (const pen of registry.pens) {
      total += pen.produced;
    }
    return total;
  };

  registry.starvedTotal = function starvedTotal() {
    let total = 0;
    for (const pen of registry.pens) {
      total += pen.starved;
    }
    return total;
  };

  registry.inventoryValue = function inventoryValue(tick) {
    let total = 0;
    for (const item of Object.keys(registry.inventory).sort()) {
      total += registry.inventory[item] * domain.unitPrice(item, tick);
    }
    return total;
  };

  registry.snapshot = function snapshot() {
    return {
      tick: registry.tick,
      cash: registry.cash,
      plotCount: registry.plotCount,
      penCount: registry.penCount,
      plots: registry.plots.map((plot) => [plot.id, plot.crop, plot.progress]),
      pens: registry.pens.map((pen) => [pen.id, pen.animal, pen.feed, pen.produced, pen.starved]),
      items: Object.keys(registry.inventory).sort().map((item) => [item, registry.inventory[item]]),
    };
  };

  registry.restore = function restore(snap) {
    registry.tick = snap.tick;
    registry.cash = snap.cash;
    registry.plotCount = snap.plotCount;
    registry.penCount = snap.penCount;
    registry.plots = snap.plots.map((row) => ({ id: row[0], crop: row[1], progress: row[2] }));
    registry.pens = snap.pens.map((row) => ({
      id: row[0], animal: row[1], feed: row[2], produced: row[3], starved: row[4],
    }));
    registry.inventory = {};
    for (const row of snap.items) {
      registry.inventory[row[0]] = row[1];
    }
  };

  registry.reset(1000, 4, 2);
  return registry;
}

module.exports = { createRegistry };
