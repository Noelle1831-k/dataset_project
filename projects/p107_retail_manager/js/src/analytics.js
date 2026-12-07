"use strict";

const parser = require("./parser");
const store = require("./store");

function demandFor(state, sku, reputation) {
  const base = 12 + Math.floor(reputation / 4);
  let demand = 0;
  if (sku.price <= sku.cost) {
    demand = Math.floor((base * 3) / 2);
  } else {
    const bp = Math.floor(((sku.price - sku.cost) * 10000) / sku.cost);
    if (bp <= 5000) {
      demand = Math.floor((base * 3) / 2);
    } else if (bp <= 10000) {
      demand = base;
    } else if (bp <= 20000) {
      demand = Math.floor((base * 3) / 4);
    } else {
      demand = Math.floor(base / 2);
    }
  }
  const count = state.staff.size;
  if (count === 0) {
    demand = Math.floor(demand / 2);
  } else {
    let bonus = count * 3;
    if (bonus > 15) {
      bonus = 15;
    }
    demand += bonus;
  }
  if (demand < 1) {
    demand = 1;
  }
  return demand;
}

function advance(state, days) {
  if (!state.ready) {
    return "STATE";
  }
  if (state.cash < 0) {
    return "BANKRUPT";
  }
  if (!parser.inRange(days, 1, parser.MAX_DAYS)) {
    return "ARG";
  }
  for (let d = 0; d < days; d += 1) {
    const bill = store.totalWages(state);
    state.wages += bill;
    state.cash -= bill;
    const startRep = state.reputation;
    let fills = 0;
    let shorts = 0;
    for (const sku of state.skus.values()) {
      if (sku.price <= 0 || sku.qty <= 0) {
        continue;
      }
      const want = demandFor(state, sku, startRep);
      let sold = want;
      if (sold > sku.qty) {
        sold = sku.qty;
      }
      if (sold < want) {
        state.lost += want - sold;
        state.stockouts += 1;
        sku.stockouts += 1;
        shorts += 1;
      } else {
        fills += 1;
      }
      if (sold > 0) {
        const revenue = sold * sku.price;
        sku.revenue += revenue;
        state.revenue += revenue;
        sku.cogs += sold * sku.cost;
        state.cogs += sold * sku.cost;
        sku.sold += sold;
        sku.qty -= sold;
        state.unitsSold += sold;
        state.cash += revenue;
      }
    }
    state.reputation = startRep + fills - 2 * shorts;
    if (state.reputation > 100) {
      state.reputation = 100;
    }
    if (state.reputation < 0) {
      state.reputation = 0;
    }
    state.day += 1;
    if (state.cash < 0) {
      break;
    }
  }
  return null;
}

function stats(state) {
  let active = 0;
  const profits = [];
  for (const sku of state.skus.values()) {
    if (sku.price > 0) {
      active += 1;
    }
    if (sku.sold > 0) {
      profits.push(sku.revenue - sku.cogs);
    }
  }
  const gross = state.revenue - state.cogs;
  const net = gross - state.wages;
  let avg = 0;
  let median = 0;
  if (profits.length > 0) {
    let total = 0;
    for (const value of profits) {
      total += value;
    }
    avg = Math.floor(total / profits.length);
    profits.sort((a, b) => a - b);
    median = profits[Math.floor((profits.length - 1) / 2)];
  }
  return (
    "STATS skus=" +
    state.skus.size +
    " active=" +
    active +
    " sold=" +
    state.unitsSold +
    " revenue=" +
    state.revenue +
    " cogs=" +
    state.cogs +
    " wages=" +
    state.wages +
    " gross=" +
    gross +
    " net=" +
    net +
    " lost=" +
    state.lost +
    " avg=" +
    avg +
    " median=" +
    median
  );
}

module.exports = { demandFor, advance, stats };
