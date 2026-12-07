"use strict";

class GameState {
  constructor() {
    this.ready = false;
    this.day = 0;
    this.cash = 0;
    this.capacity = 0;
    this.reputation = 0;
    this.unitsSold = 0;
    this.revenue = 0;
    this.cogs = 0;
    this.wages = 0;
    this.lost = 0;
    this.stockouts = 0;
    this.skus = new Map();
    this.staff = new Map();
  }

  reset(cash, capacity) {
    this.ready = true;
    this.day = 0;
    this.cash = cash;
    this.capacity = capacity;
    this.reputation = 50;
    this.unitsSold = 0;
    this.revenue = 0;
    this.cogs = 0;
    this.wages = 0;
    this.lost = 0;
    this.stockouts = 0;
    this.skus = new Map();
    this.staff = new Map();
  }
}

function newState(cash, capacity) {
  const state = new GameState();
  state.reset(cash, capacity);
  return state;
}

function findSku(state, skuId) {
  if (state.skus.has(skuId)) {
    return state.skus.get(skuId);
  }
  return null;
}

function makeSku(skuId) {
  return {
    id: skuId,
    qty: 0,
    cost: 0,
    price: 0,
    sold: 0,
    revenue: 0,
    cogs: 0,
    stockouts: 0,
  };
}

function usedCapacity(state) {
  let total = 0;
  for (const sku of state.skus.values()) {
    total += sku.qty;
  }
  return total;
}

function staffCount(state) {
  return state.staff.size;
}

function totalWages(state) {
  let total = 0;
  for (const wage of state.staff.values()) {
    total += wage;
  }
  return total;
}

function snapshot(state) {
  const skus = new Map();
  for (const [skuId, sku] of state.skus.entries()) {
    skus.set(skuId, Object.assign({}, sku));
  }
  const staff = new Map();
  for (const [empId, wage] of state.staff.entries()) {
    staff.set(empId, wage);
  }
  return {
    ready: state.ready,
    day: state.day,
    cash: state.cash,
    capacity: state.capacity,
    reputation: state.reputation,
    unitsSold: state.unitsSold,
    revenue: state.revenue,
    cogs: state.cogs,
    wages: state.wages,
    lost: state.lost,
    stockouts: state.stockouts,
    skus,
    staff,
  };
}

function restore(state, snap) {
  state.ready = snap.ready;
  state.day = snap.day;
  state.cash = snap.cash;
  state.capacity = snap.capacity;
  state.reputation = snap.reputation;
  state.unitsSold = snap.unitsSold;
  state.revenue = snap.revenue;
  state.cogs = snap.cogs;
  state.wages = snap.wages;
  state.lost = snap.lost;
  state.stockouts = snap.stockouts;
  state.skus = new Map();
  for (const [skuId, sku] of snap.skus.entries()) {
    state.skus.set(skuId, Object.assign({}, sku));
  }
  state.staff = new Map(snap.staff);
}

module.exports = {
  GameState,
  newState,
  findSku,
  makeSku,
  usedCapacity,
  staffCount,
  totalWages,
  snapshot,
  restore,
};
