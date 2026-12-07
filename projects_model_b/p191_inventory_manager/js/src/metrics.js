"use strict";

function serviceScore(item) {
  if (item.received <= 0) {
    return 0;
  }
  return Math.floor(item.sold * 10000 / item.received);
}

function medianLower(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((ordered.length - 1) * pct / 100);
  return ordered[index];
}

function evaluate(registry, state) {
  const items = registry.sortedItems();
  const stocks = items.map((item) => item.stock);
  const units = stocks.reduce((total, value) => total + value, 0);
  const value = items.reduce((total, item) => total + item.stock * item.unitCost, 0);
  const fillBps = state.demand > 0
    ? Math.floor(state.filled * 10000 / state.demand) : 0;
  const turnover = value > 0
    ? Math.floor(state.cogs * 10000 / value) : 0;
  return {
    skus: items.length,
    units,
    value,
    cash: state.cash,
    revenue: state.revenue,
    cogs: state.cogs,
    profit: state.revenue - state.cogs,
    demand: state.demand,
    filled: state.filled,
    stockouts: state.stockouts,
    fill_bps: fillBps,
    turnover_bps: turnover,
    avg_stock: items.length > 0 ? Math.floor(units / items.length) : 0,
    median_stock: medianLower(stocks),
    p90_stock: percentile(stocks, 90),
    low: registry.lowCount(),
    out: registry.outCount(),
  };
}

function reportLine(summary) {
  const keys = [
    "skus", "units", "value", "cash", "revenue", "cogs", "profit",
    "demand", "filled", "stockouts", "fill_bps", "turnover_bps",
    "avg_stock", "median_stock", "p90_stock", "low", "out",
  ];
  const body = keys.map((key) => `${key}=${summary[key]}`).join(" ");
  return `REPORT ${body}`;
}

module.exports = { evaluate, medianLower, percentile, reportLine, serviceScore };
