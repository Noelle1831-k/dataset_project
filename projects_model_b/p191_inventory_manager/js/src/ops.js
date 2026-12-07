"use strict";

const {
  DomainError,
  MAX_MONEY,
  MAX_UNITS,
  cloneItem,
  weightedCost,
  buildItem,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function freshState() {
  return {
    capacity: 0,
    budget: 0,
    cash: 0,
    revenue: 0,
    cogs: 0,
    demand: 0,
    filled: 0,
    stockouts: 0,
    initialized: false,
  };
}

function createEngine() {
  const engine = {
    state: freshState(),
    registry: createRegistry(),
    journal: createJournal(),
  };

  engine.reset = function reset(capacity, budget) {
    engine.registry = createRegistry();
    engine.journal = createJournal();
    engine.state = freshState();
    engine.state.capacity = capacity;
    engine.state.budget = budget;
    engine.state.cash = budget;
    engine.state.initialized = true;
  };

  engine.ensureActive = function ensureActive() {
    if (!engine.state.initialized) {
      throw new DomainError("STATE");
    }
  };

  engine.add = function add(sku, price, cost, reorder) {
    engine.ensureActive();
    if (engine.registry.find(sku) !== null) {
      throw new DomainError("DUP");
    }
    const item = buildItem(sku, price, cost, reorder);
    engine.journal.record(engine.state, null, sku);
    engine.registry.add(item);
    return item;
  };

  engine.receive = function receive(sku, qty, unitCost) {
    engine.ensureActive();
    const item = engine.registry.get(sku);
    if (qty <= 0 || qty > MAX_UNITS) {
      throw new DomainError("ARG");
    }
    const incoming = unitCost === undefined ? item.unitCost : unitCost;
    if (incoming < 0 || incoming > MAX_MONEY) {
      throw new DomainError("ARG");
    }
    const purchase = qty * incoming;
    if (item.stock + qty > engine.state.capacity) {
      throw new DomainError("CAPACITY");
    }
    if (purchase > engine.state.cash) {
      throw new DomainError("FUNDS");
    }
    engine.journal.record(engine.state, item, sku);
    item.unitCost = weightedCost(item.stock, item.unitCost, qty, incoming);
    item.stock += qty;
    item.received += qty;
    engine.state.cash -= purchase;
    return item;
  };

  engine.sell = function sell(sku, qty, price) {
    engine.ensureActive();
    const item = engine.registry.get(sku);
    if (qty <= 0 || qty > MAX_UNITS) {
      throw new DomainError("ARG");
    }
    const salePrice = price === undefined ? item.price : price;
    if (salePrice < 0 || salePrice > MAX_MONEY) {
      throw new DomainError("ARG");
    }
    engine.journal.record(engine.state, item, sku);
    const filled = Math.min(item.stock, qty);
    const shortfall = qty - filled;
    const earned = filled * salePrice;
    item.stock -= filled;
    item.sold += filled;
    item.stockouts += shortfall;
    engine.state.cash += earned;
    engine.state.revenue += earned;
    engine.state.cogs += filled * item.unitCost;
    engine.state.demand += qty;
    engine.state.filled += filled;
    engine.state.stockouts += shortfall;
    return { item, filled, shortfall, earned };
  };

  engine.rollback = function rollback(steps) {
    engine.ensureActive();
    engine.journal.rollback(engine, steps);
    return engine.journal.size();
  };

  return engine;
}

module.exports = { createEngine, freshState, cloneItem };
