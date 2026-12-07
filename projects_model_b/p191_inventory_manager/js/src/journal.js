"use strict";

const { DomainError, cloneItem } = require("./domain");

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function size() {
    return entries.length;
  }

  function record(state, item, sku) {
    entries.push({
      sku,
      existed: item !== null && item !== undefined,
      item: item === null || item === undefined ? null : cloneItem(item),
      cash: state.cash,
      revenue: state.revenue,
      cogs: state.cogs,
      demand: state.demand,
      filled: state.filled,
      stockouts: state.stockouts,
    });
  }

  function rollback(engine, steps) {
    if (steps <= 0 || steps > entries.length) {
      throw new DomainError("ROLLBACK");
    }
    for (let count = 0; count < steps; count += 1) {
      const entry = entries.pop();
      if (entry.existed) {
        engine.registry.put(cloneItem(entry.item));
      } else {
        engine.registry.remove(entry.sku);
      }
      engine.state.cash = entry.cash;
      engine.state.revenue = entry.revenue;
      engine.state.cogs = entry.cogs;
      engine.state.demand = entry.demand;
      engine.state.filled = entry.filled;
      engine.state.stockouts = entry.stockouts;
    }
  }

  return { clear, record, rollback, size };
}

module.exports = { createJournal };
