"use strict";

const {
  CAPITAL_MAX,
  PRICE_MAX,
  REPUTATION_MAX,
  STOCK_MAX,
  DomainFailure,
  createEmptyState,
  clamp,
  equityValue,
  validateBounds,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function truncDiv(value, divisor) {
  if (value >= 0) {
    return Math.floor(value / divisor);
  }
  return -Math.floor(-value / divisor);
}

function createEngine() {
  let state = createEmptyState();
  const registry = createRegistry(state);
  const journal = createJournal();

  function getState() {
    return state;
  }

  function ensureActive() {
    if (!state.initialized) {
      throw new DomainFailure("ERR STATE");
    }
  }

  function initialize(capital, reputation) {
    if (capital < 0 || capital > CAPITAL_MAX) {
      throw new DomainFailure("ERR ARG");
    }
    if (reputation < 0 || reputation > REPUTATION_MAX) {
      throw new DomainFailure("ERR ARG");
    }
    state = createEmptyState();
    state.capital = capital;
    state.reputation = reputation;
    state.initialized = true;
    registry.attach(state);
    journal.reset(state, "INIT");
    return state;
  }

  function openProduct(sku, price, cost, stock) {
    ensureActive();
    validateBounds(price, cost, stock);
    const outlay = cost * stock;
    if (outlay > state.capital) {
      throw new DomainFailure("ERR CAPITAL");
    }
    const item = registry.add(sku, price, cost, stock);
    state.capital -= outlay;
    journal.record(state, "OPEN " + sku);
    return item;
  }

  function updateProduct(sku, price, stock) {
    ensureActive();
    if (price === null && stock === null) {
      throw new DomainFailure("ERR SYNTAX");
    }
    const item = registry.get(sku);
    if (price !== null && (price < 1 || price > PRICE_MAX)) {
      throw new DomainFailure("ERR ARG");
    }
    if (stock !== null && (stock < 0 || stock > STOCK_MAX)) {
      throw new DomainFailure("ERR ARG");
    }
    const nextStock = stock === null ? item.stock : stock;
    const delta = nextStock - item.stock;
    if (delta > 0) {
      const outlay = delta * item.cost;
      if (outlay > state.capital) {
        throw new DomainFailure("ERR CAPITAL");
      }
      state.capital -= outlay;
    } else if (delta < 0) {
      state.capital += -delta * item.cost;
    }
    if (price !== null) {
      item.price = price;
    }
    item.stock = nextStock;
    journal.record(state, "UPDATE " + sku);
    return item;
  }

  function demandFor(item, reputation) {
    const spread = (item.price - item.cost) * 100;
    const markupPct = truncDiv(spread, item.price);
    const factor = 120 - truncDiv(markupPct, 2);
    const attraction = 200 + Math.floor(reputation / 5);
    const raw = attraction * factor;
    if (raw <= 0) {
      return 0;
    }
    return Math.floor(raw / 10000);
  }

  function step(ticks) {
    ensureActive();
    if (ticks < 1 || ticks > 1000) {
      throw new DomainFailure("ERR ARG");
    }
    let soldTotal = 0;
    let revenueTotal = 0;
    let marginTotal = 0;
    let stockoutTotal = 0;
    for (let turn = 0; turn < ticks; turn += 1) {
      state.tick += 1;
      const startReputation = state.reputation;
      let tickSold = 0;
      let tickStockouts = 0;
      for (const item of registry.sortedProducts()) {
        const demand = demandFor(item, startReputation);
        const sold = Math.min(demand, item.stock);
        if (demand > item.stock) {
          tickStockouts += 1;
        }
        if (sold <= 0) {
          continue;
        }
        const revenue = sold * item.price;
        const margin = sold * (item.price - item.cost);
        item.stock -= sold;
        item.sold += sold;
        item.revenue += revenue;
        item.margin += margin;
        state.capital += revenue;
        tickSold += sold;
        soldTotal += sold;
        revenueTotal += revenue;
        marginTotal += margin;
      }
      if (tickSold > 0) {
        state.reputation += Math.min(200, tickSold * 2);
      }
      state.reputation -= 120 * tickStockouts;
      state.reputation = clamp(state.reputation, 0, REPUTATION_MAX);
      stockoutTotal += tickStockouts;
    }
    journal.record(state, "STEP " + String(ticks));
    return {
      ticks,
      sold: soldTotal,
      revenue: revenueTotal,
      margin: marginTotal,
      stockouts: stockoutTotal,
    };
  }

  function rollback(steps) {
    ensureActive();
    if (steps < 1 || steps > 1000) {
      throw new DomainFailure("ERR ARG");
    }
    state = journal.rollback(steps);
    registry.attach(state);
    return state;
  }

  function summarize() {
    return {
      tick: state.tick,
      products: registry.count(),
      capital: state.capital,
      inventory: registry.inventoryValue(),
      equity: equityValue(state),
      reputation: state.reputation,
      history: journal.depth(),
      events: journal.events,
    };
  }

  return {
    getState,
    ensureActive,
    initialize,
    openProduct,
    updateProduct,
    step,
    rollback,
    summarize,
  };
}

module.exports = { createEngine, truncDiv };
