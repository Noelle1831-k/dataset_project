"use strict";

const { ERR, arity } = require("./parser");
const { totalOnhand } = require("./store");

function medianCost(state) {
  const values = [];
  const names = Object.keys(state.skus);
  for (let i = 0; i < names.length; i += 1) {
    const sku = state.skus[names[i]];
    if (sku.onHand > 0) {
      values.push(sku.avgCost);
    }
  }
  values.sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return values[(count - 1) / 2];
  }
  const low = values[count / 2 - 1];
  const high = values[count / 2];
  return Math.floor((low + high) / 2);
}

function totals(state) {
  const agg = { revenue: 0, sold: 0, demand: 0, stockouts: 0 };
  const names = Object.keys(state.skus);
  for (let i = 0; i < names.length; i += 1) {
    const sku = state.skus[names[i]];
    agg.revenue += sku.revenue;
    agg.sold += sku.sold;
    agg.demand += sku.demand;
    agg.stockouts += sku.stockouts;
  }
  return agg;
}

function ratios(state) {
  const agg = totals(state);
  const onhand = totalOnhand(state);
  const stockBps = Math.floor((agg.stockouts * 10000) / Math.max(1, agg.demand));
  const turnBps = Math.floor((agg.sold * 10000) / Math.max(1, onhand));
  return { stockBps, turnBps, onhand, agg };
}

function statsCommand(state, tokens) {
  if (!arity(tokens, 1)) {
    return ERR.ARGS;
  }
  if (!state.ready) {
    return ERR.STATE;
  }
  const view = ratios(state);
  const agg = view.agg;
  const base = Math.max(1, state.cogs);
  const revenueYield = Math.floor((agg.revenue * 10000) / base);
  const holdingDrag = Math.floor((state.holding * 10000) / base);
  const score = revenueYield - holdingDrag;
  return (
    "STATS skus=" + Object.keys(state.skus).length +
    " onhand=" + view.onhand +
    " cash=" + state.cash +
    " revenue=" + agg.revenue +
    " cogs=" + state.cogs +
    " holding=" + state.holding +
    " sold=" + agg.sold +
    " stockout_bps=" + view.stockBps +
    " turnover_bps=" + view.turnBps +
    " median_cost=" + medianCost(state) +
    " score=" + score
  );
}

module.exports = { medianCost, totals, ratios, statsCommand };
