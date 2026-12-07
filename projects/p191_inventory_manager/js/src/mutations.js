"use strict";

const { ERR, arity, intArg, validSku } = require("./parser");
const { accrueHolding, ensureSku, totalOnhand } = require("./store");
const { push } = require("./history");

const MAX_HISTORY = 64;

function trimHistory(state) {
  while (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function buyCommand(state, tokens) {
  if (!arity(tokens, 4)) {
    return ERR.ARGS;
  }
  const qty = intArg(tokens, 2);
  const cost = intArg(tokens, 3);
  if (qty === null || cost === null) {
    return ERR.ARGS;
  }
  if (qty < 1 || cost < 0) {
    return ERR.RANGE;
  }
  if (!validSku(tokens[1])) {
    return ERR.SKU;
  }
  if (!state.ready) {
    return ERR.STATE;
  }
  const spend = qty * cost;
  if (spend > state.cash) {
    return ERR.CASH;
  }
  if (totalOnhand(state) + qty > state.capacity) {
    return ERR.CAPACITY;
  }
  const sku = ensureSku(state, tokens[1]);
  push(state);
  const pooled = sku.onHand * sku.avgCost + spend;
  sku.avgCost = Math.floor(pooled / (sku.onHand + qty));
  sku.onHand += qty;
  state.cash -= spend;
  state.tick += 1;
  accrueHolding(state);
  trimHistory(state);
  return "OK BUY " + sku.name + " " + sku.onHand + " " + state.cash;
}

function sellCommand(state, tokens) {
  if (!arity(tokens, 4)) {
    return ERR.ARGS;
  }
  const qty = intArg(tokens, 2);
  const price = intArg(tokens, 3);
  if (qty === null || price === null) {
    return ERR.ARGS;
  }
  if (qty < 1 || price < 0) {
    return ERR.RANGE;
  }
  if (!validSku(tokens[1])) {
    return ERR.SKU;
  }
  if (!state.ready) {
    return ERR.STATE;
  }
  const sku = ensureSku(state, tokens[1]);
  push(state);
  const fulfilled = qty < sku.onHand ? qty : sku.onHand;
  const missed = qty - fulfilled;
  const earned = fulfilled * price;
  sku.onHand -= fulfilled;
  sku.sold += fulfilled;
  sku.revenue += earned;
  sku.demand += qty;
  sku.stockouts += missed;
  state.cash += earned;
  state.cogs += fulfilled * sku.avgCost;
  state.tick += 1;
  accrueHolding(state);
  trimHistory(state);
  return "OK SELL " + sku.name + " " + fulfilled + " " + missed + " " + state.cash;
}

module.exports = { MAX_HISTORY, trimHistory, buyCommand, sellCommand };
