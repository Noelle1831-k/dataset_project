"use strict";

const { ERR, arity, intArg } = require("./parser");

function compareRows(a, b) {
  if (b.revenue !== a.revenue) {
    return b.revenue - a.revenue;
  }
  if (a.name < b.name) {
    return -1;
  }
  if (a.name > b.name) {
    return 1;
  }
  return 0;
}

function order(state) {
  const rows = Object.keys(state.skus).map((name) => state.skus[name]);
  rows.sort(compareRows);
  return rows;
}

function topK(state, k) {
  const rows = order(state);
  if (k < rows.length) {
    return rows.slice(0, k);
  }
  return rows;
}

function rankCommand(state, tokens) {
  if (!arity(tokens, 2)) {
    return ERR.ARGS;
  }
  const k = intArg(tokens, 1);
  if (k === null) {
    return ERR.ARGS;
  }
  if (k < 1) {
    return ERR.RANGE;
  }
  if (!state.ready) {
    return ERR.STATE;
  }
  const rows = topK(state, k);
  const lines = ["RANK " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const sku = rows[i];
    lines.push((i + 1) + " " + sku.name + " " + sku.revenue + " " + sku.sold);
  }
  return lines.join("\n");
}

function leader(state) {
  const rows = order(state);
  return rows.length > 0 ? rows[0] : null;
}

module.exports = { compareRows, order, topK, rankCommand, leader };
