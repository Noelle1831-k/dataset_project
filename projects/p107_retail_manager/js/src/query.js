"use strict";

const store = require("./store");

function skuLine(sku) {
  const profit = sku.revenue - sku.cogs;
  return (
    "SKU " +
    sku.id +
    " qty=" +
    sku.qty +
    " cost=" +
    sku.cost +
    " price=" +
    sku.price +
    " sold=" +
    sku.sold +
    " revenue=" +
    sku.revenue +
    " profit=" +
    profit
  );
}

function stateLine(state, used) {
  let status = "OK";
  if (state.cash < 0) {
    status = "BANKRUPT";
  }
  return (
    "STATE day=" +
    state.day +
    " cash=" +
    state.cash +
    " capacity=" +
    state.capacity +
    " used=" +
    used +
    " rep=" +
    state.reputation +
    " staff=" +
    state.staff.size +
    " status=" +
    status
  );
}

function stateReport(state) {
  return [stateLine(state, store.usedCapacity(state))];
}

function skuList(state) {
  const ids = Array.from(state.skus.keys()).sort();
  const lines = ["LIST " + ids.length];
  for (const skuId of ids) {
    lines.push(skuLine(state.skus.get(skuId)));
  }
  return lines;
}

function querySku(state, skuId) {
  if (!state.skus.has(skuId)) {
    return null;
  }
  return skuLine(state.skus.get(skuId));
}

module.exports = { skuLine, stateLine, stateReport, skuList, querySku };
