"use strict";
// Read-only queries: category listings, top-K slices and scans.

const parser = require("./parser");
const ranking = require("./ranking");

function listCategory(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const cat = tokens[1];
  if (!parser.validCat(cat)) {
    return ["ERR CAT"];
  }
  const kept = [];
  const rows = store.allItems();
  for (let i = 0; i < rows.length; i += 1) {
    if (rows[i].cat === cat) {
      kept.push(rows[i]);
    }
  }
  const ordered = ranking.byAmountThenId(kept);
  const lines = ["LIST " + cat + " " + ordered.length];
  for (let i = 0; i < ordered.length; i += 1) {
    const exp = ordered[i];
    lines.push(exp.eid + " " + exp.amount + " " + exp.day);
  }
  return lines;
}

function topExpenses(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!/^[0-9]+$/.test(tokens[1])) {
    return ["ERR SYNTAX"];
  }
  const k = parser.parseUint(tokens[1], parser.MAX_TOP);
  if (k === null || k < 1) {
    return ["ERR ARG"];
  }
  const ordered = ranking.byAmountThenId(store.allItems());
  const shown = k < ordered.length ? k : ordered.length;
  const lines = ["TOP " + k + " " + shown];
  for (let index = 0; index < shown; index += 1) {
    const exp = ordered[index];
    lines.push(exp.eid + " " + exp.cat + " " + exp.amount);
  }
  return lines;
}

function categoryRows(store, cat) {
  const kept = [];
  for (const exp of store.allItems()) {
    if (exp.cat === cat) {
      kept.push(exp);
    }
  }
  return ranking.byAmountThenId(kept);
}

module.exports = { listCategory, topExpenses, categoryRows };
