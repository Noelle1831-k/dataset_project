"use strict";

const MAX_STORES = 64;
const MAX_SKUS = 32;
const MAX_STOCK = 100000;

function makeStore(sid, region, initialCash) {
  return {
    sid, region, initialCash, cash: initialCash,
    revenue: 0, units: 0, days: 0, liftBps: 0, liftDays: 0,
    items: {},
  };
}

function getSku(store, name) {
  return Object.prototype.hasOwnProperty.call(store.items, name)
    ? store.items[name] : null;
}

function addStock(store, name, qty, unitCost) {
  let item = getSku(store, name);
  if (item === null) {
    item = { name, qty, avgCost: unitCost, price: 0 };
    store.items[name] = item;
  } else {
    const totalQty = item.qty + qty;
    item.avgCost = Math.floor((item.qty * item.avgCost + qty * unitCost) / totalQty);
    item.qty = totalQty;
  }
  store.cash -= qty * unitCost;
  return item;
}

function inventoryValue(store) {
  let total = 0;
  for (const name of Object.keys(store.items)) {
    total += store.items[name].qty * store.items[name].avgCost;
  }
  return total;
}

function stockUnits(store) {
  let total = 0;
  for (const name of Object.keys(store.items)) total += store.items[name].qty;
  return total;
}

function netProfit(store) {
  return store.cash + inventoryValue(store) - store.initialCash;
}

function demandFor(item) {
  const reference = Math.floor(item.avgCost * 5 / 2);
  const band = Math.max(1, Math.floor(reference / 4));
  let adjust;
  if (item.price <= reference) adjust = Math.floor((reference - item.price) / band);
  else adjust = -Math.floor((item.price - reference) / band);
  return Math.max(1, Math.min(20, 3 + adjust));
}

function sellDay(store) {
  let revenue = 0;
  let units = 0;
  const names = Object.keys(store.items).sort();
  for (const name of names) {
    const item = store.items[name];
    if (item.price <= 0 || item.qty <= 0) continue;
    let demand = demandFor(item) + Math.floor(store.liftBps / 250);
    demand = Math.max(1, Math.min(20, demand));
    const sold = Math.min(item.qty, demand);
    item.qty -= sold;
    revenue += sold * item.price;
    units += sold;
  }
  store.cash += revenue;
  store.revenue += revenue;
  store.units += units;
  return { revenue, units };
}

module.exports = {
  MAX_STORES, MAX_SKUS, MAX_STOCK, makeStore, getSku, addStock,
  inventoryValue, stockUnits, netProfit, demandFor, sellDay,
};
