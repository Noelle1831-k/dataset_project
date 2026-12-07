"use strict";

const { ERR, arity } = require("./parser");
const { makeSku } = require("./store");

const MAX_SNAPSHOT = 64;

function capture(state) {
  const rows = {};
  const names = Object.keys(state.skus);
  for (let i = 0; i < names.length; i += 1) {
    const sku = state.skus[names[i]];
    rows[sku.name] = [
      sku.onHand,
      sku.avgCost,
      sku.sold,
      sku.revenue,
      sku.stockouts,
      sku.demand,
    ];
  }
  return {
    cash: state.cash,
    capacity: state.capacity,
    tick: state.tick,
    holding: state.holding,
    cogs: state.cogs,
    rows: rows,
  };
}

function push(state) {
  state.history.push(capture(state));
  while (state.history.length > MAX_SNAPSHOT) {
    state.history.shift();
  }
}

function apply(state, snap) {
  state.cash = snap.cash;
  state.capacity = snap.capacity;
  state.tick = snap.tick + 1;
  state.holding = snap.holding;
  state.cogs = snap.cogs;
  const rebuilt = {};
  const names = Object.keys(snap.rows);
  for (let i = 0; i < names.length; i += 1) {
    const name = names[i];
    const row = snap.rows[name];
    const sku = makeSku(name);
    sku.onHand = row[0];
    sku.avgCost = row[1];
    sku.sold = row[2];
    sku.revenue = row[3];
    sku.stockouts = row[4];
    sku.demand = row[5];
    rebuilt[name] = sku;
  }
  state.skus = rebuilt;
}

function undoCommand(state, tokens) {
  if (!arity(tokens, 1)) {
    return ERR.ARGS;
  }
  if (!state.ready) {
    return ERR.STATE;
  }
  if (state.history.length === 0) {
    return ERR.UNDO;
  }
  apply(state, state.history.pop());
  return "OK UNDO " + state.tick + " " + state.cash;
}

function empty(state) {
  state.history = [];
}

module.exports = { MAX_SNAPSHOT, capture, push, apply, undoCommand, empty };
