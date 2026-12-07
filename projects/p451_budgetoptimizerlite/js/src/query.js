"use strict";

const parser = require("./parser");

function rowOf(e) {
  return "ENTRY " + e.eid + " " + e.kind + " " + e.amount + " " + e.cat + " " +
    e.goal + " " + e.prio + " " + e.balance();
}

function select(st, kind) {
  const out = [];
  for (const eid of st.idsSorted()) {
    const e = st.find(eid);
    if (kind === "ALL" || e.kind === kind) {
      out.push(e);
    }
  }
  return out;
}

function listCategoryRows(st, cat) {
  const rows = st.byCategory(cat);
  const lines = [];
  for (const e of rows) {
    lines.push(rowOf(e));
  }
  lines.push("SUBCAT " + cat + " " + rows.length);
  return lines;
}

function listEntries(st, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const [selector, code] = parser.parseSelector(tokens[1]);
  if (code !== null) {
    const [cat, catCode] = parser.parseCat(tokens[1]);
    if (catCode !== null) {
      return ["ERR " + catCode];
    }
    return listCategoryRows(st, cat);
  }
  const rows = select(st, selector);
  const lines = [];
  for (const e of rows) {
    lines.push(rowOf(e));
  }
  lines.push("TOTAL " + rows.length);
  return lines;
}

function overGoal(st) {
  const hits = [];
  for (const e of st.expenses()) {
    if (e.goal <= 0) {
      continue;
    }
    if (e.amount > e.goal) {
      hits.push(e);
    }
  }
  return hits;
}

function inBand(st, low, high) {
  const hits = [];
  for (const eid of st.idsSorted()) {
    const e = st.find(eid);
    if (e.amount < low) {
      continue;
    }
    if (e.amount > high) {
      continue;
    }
    hits.push(e);
  }
  return hits;
}

module.exports = { rowOf, select, listEntries, listCategoryRows, overGoal, inBand };
