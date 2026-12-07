"use strict";

const { ERR, arity, validSku } = require("./parser");
const { findSku, skuNames } = require("./store");

function queryCommand(state, tokens) {
  if (!arity(tokens, 2)) {
    return ERR.ARGS;
  }
  if (!validSku(tokens[1])) {
    return ERR.SKU;
  }
  if (!state.ready) {
    return ERR.STATE;
  }
  const sku = findSku(state, tokens[1]);
  if (sku === undefined) {
    return ERR.NOENT;
  }
  return (
    "SKU " + sku.name + " onhand=" + sku.onHand + " avg_cost=" + sku.avgCost +
    " sold=" + sku.sold + " revenue=" + sku.revenue +
    " stockouts=" + sku.stockouts + " demand=" + sku.demand
  );
}

function matching(state, predicate) {
  const names = skuNames(state);
  const hits = [];
  for (let i = 0; i < names.length; i += 1) {
    if (predicate(state.skus[names[i]])) {
      hits.push(names[i]);
    }
  }
  hits.sort();
  return hits;
}

function lowStock(state, threshold) {
  return matching(state, (sku) => sku.onHand < threshold);
}

module.exports = { queryCommand, matching, lowStock };
