"use strict";

const HOLD_RATE = 1;

function createState() {
  return {
    ready: false,
    cash: 0,
    capacity: 0,
    tick: 0,
    holding: 0,
    cogs: 0,
    skus: {},
    history: [],
  };
}

function newState(cash, capacity) {
  const state = createState();
  state.ready = true;
  state.cash = cash;
  state.capacity = capacity;
  return state;
}

function makeSku(name) {
  return {
    name: name,
    onHand: 0,
    avgCost: 0,
    sold: 0,
    revenue: 0,
    stockouts: 0,
    demand: 0,
  };
}

function findSku(state, name) {
  if (Object.prototype.hasOwnProperty.call(state.skus, name)) {
    return state.skus[name];
  }
  return undefined;
}

function ensureSku(state, name) {
  let sku = findSku(state, name);
  if (sku === undefined) {
    sku = makeSku(name);
    state.skus[name] = sku;
  }
  return sku;
}

function skuNames(state) {
  return Object.keys(state.skus);
}

function totalOnhand(state) {
  let units = 0;
  const names = skuNames(state);
  for (let i = 0; i < names.length; i += 1) {
    units += state.skus[names[i]].onHand;
  }
  return units;
}

function skuCount(state) {
  return Object.keys(state.skus).length;
}

function accrueHolding(state) {
  state.holding += totalOnhand(state) * HOLD_RATE;
}

module.exports = {
  HOLD_RATE,
  createState,
  newState,
  makeSku,
  findSku,
  ensureSku,
  skuNames,
  totalOnhand,
  skuCount,
  accrueHolding,
};
