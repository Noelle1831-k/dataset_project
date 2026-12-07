"use strict";

// Read-only scans: listings, filtered searches and range predicates.

const { Err, argInt, idiv, inRange, need, skuArg } = require("./parser");

function empLine(rec) {
  return "EMP " + rec.id + " " + rec.name + " " + rec.skill + " " + rec.salary;
}

function query(state, toks) {
  if (toks.length < 2) {
    throw new Err("SYNTAX");
  }
  const sub = toks[1].toUpperCase();
  if (sub === "EMP") {
    need(toks, 2);
    return listEmployees(state);
  }
  if (sub === "INV") {
    need(toks, 2);
    return listInventory(state);
  }
  if (sub === "SKU") {
    need(toks, 3);
    return showSku(state, toks);
  }
  if (sub === "EMPMIN") {
    need(toks, 3);
    return strongEmployees(state, toks);
  }
  if (sub === "LOWSTOCK") {
    need(toks, 3);
    return lowStock(state, toks);
  }
  throw new Err("UNKNOWN");
}

function listEmployees(state) {
  const out = [];
  for (const empId of state.empIds()) {
    out.push(empLine(state.employees.get(empId)));
  }
  out.push("END " + out.length);
  return out;
}

function listInventory(state) {
  const out = [];
  for (const key of state.skuKeys()) {
    const rec = state.skus.get(key);
    let avg = 0;
    if (rec.qty > 0) {
      avg = idiv(rec.basis, rec.qty);
    }
    out.push("INV " + key + " " + rec.qty + " " + rec.price + " " + avg);
  }
  out.push("END " + out.length);
  return out;
}

function showSku(state, toks) {
  const key = skuArg(toks[2]);
  if (!state.skus.has(key)) {
    throw new Err("NOT_FOUND");
  }
  const rec = state.skus.get(key);
  let avg = 0;
  if (rec.qty > 0) {
    avg = idiv(rec.basis, rec.qty);
  }
  return ["SKU " + key + " " + rec.qty + " " + rec.price + " " + avg + " " + rec.basis];
}

function strongEmployees(state, toks) {
  const floor = inRange(argInt(toks, 2), 0, 100);
  const rows = [];
  for (const empId of state.empIds()) {
    const rec = state.employees.get(empId);
    if (rec.skill < floor) {
      continue;
    }
    rows.push(rec);
  }
  rows.sort((left, right) => {
    if (left.skill !== right.skill) {
      return right.skill - left.skill;
    }
    return left.id - right.id;
  });
  const out = [];
  for (const rec of rows) {
    out.push(empLine(rec));
  }
  out.push("END " + out.length);
  return out;
}

function lowStock(state, toks) {
  const limit = inRange(argInt(toks, 2), 0, 100000);
  const rows = [];
  for (const key of state.skuKeys()) {
    const rec = state.skus.get(key);
    if (rec.qty > limit) {
      continue;
    }
    rows.push([rec.qty, key]);
  }
  rows.sort((left, right) => {
    if (left[0] !== right[0]) {
      return left[0] - right[0];
    }
    return left[1] < right[1] ? -1 : left[1] > right[1] ? 1 : 0;
  });
  const out = [];
  for (const row of rows) {
    out.push("LOW " + row[1] + " " + row[0]);
  }
  out.push("END " + out.length);
  return out;
}

module.exports = { query, empLine, listEmployees, listInventory, showSku, strongEmployees, lowStock };
