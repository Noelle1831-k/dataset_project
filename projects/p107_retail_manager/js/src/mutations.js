"use strict";

const parser = require("./parser");
const store = require("./store");

function stock(state, skuId, qty, unitCost) {
  if (!state.ready) {
    return "STATE";
  }
  if (!parser.validId(skuId)) {
    return "ARG";
  }
  if (!parser.inRange(qty, 1, parser.MAX_QTY)) {
    return "ARG";
  }
  if (!parser.inRange(unitCost, 1, parser.MAX_COST)) {
    return "ARG";
  }
  const sku = store.findSku(state, skuId);
  const used = store.usedCapacity(state);
  if (used + qty > state.capacity) {
    return "CAPACITY";
  }
  const total = qty * unitCost;
  if (total > state.cash) {
    return "CASH";
  }
  if (sku === null) {
    const created = store.makeSku(skuId);
    created.qty = qty;
    created.cost = unitCost;
    state.skus.set(skuId, created);
  } else {
    const oldQty = sku.qty;
    const oldCost = sku.cost;
    sku.cost = Math.floor((oldQty * oldCost + qty * unitCost) / (oldQty + qty));
    sku.qty = oldQty + qty;
  }
  state.cash -= total;
  return null;
}

function setPrice(state, skuId, price) {
  if (!state.ready) {
    return "STATE";
  }
  if (!parser.validId(skuId)) {
    return "ARG";
  }
  if (!parser.inRange(price, 1, parser.MAX_PRICE)) {
    return "ARG";
  }
  const sku = store.findSku(state, skuId);
  if (sku === null) {
    return "NO_SKU";
  }
  sku.price = price;
  return null;
}

function staff(state, empId, wage) {
  if (!state.ready) {
    return "STATE";
  }
  if (!parser.validId(empId)) {
    return "ARG";
  }
  if (!parser.inRange(wage, 0, parser.MAX_WAGE)) {
    return "ARG";
  }
  if (wage === 0) {
    if (!state.staff.has(empId)) {
      return "NO_EMP";
    }
    state.staff.delete(empId);
    return null;
  }
  if (!state.staff.has(empId) && state.staff.size >= parser.MAX_STAFF) {
    return "LIMIT";
  }
  state.staff.set(empId, wage);
  return null;
}

module.exports = { stock, setPrice, staff };
