"use strict";

const {
  toInt, validPlan, validOp, validNumField, compare,
} = require("./parser");
const { fieldValue } = require("./store");

function parseFilter(args) {
  if (args.length !== 4) {
    return { status: "ERR ARGS", spec: null };
  }
  const plan = args[0];
  const field = args[1];
  const op = args[2];
  const raw = args[3];
  if (plan !== "*" && !validPlan(plan)) {
    return { status: "ERR PLAN", spec: null };
  }
  if (!validNumField(field)) {
    return { status: "ERR FIELD", spec: null };
  }
  if (!validOp(op)) {
    return { status: "ERR OP", spec: null };
  }
  const value = toInt(raw);
  if (value === null) {
    return { status: "ERR ARGS", spec: null };
  }
  return { status: "OK", spec: { plan: plan, field: field, op: op, value: value } };
}

function select(store, spec) {
  const hits = [];
  for (const record of store.records()) {
    if (spec.plan !== "*" && record.plan !== spec.plan) {
      continue;
    }
    const actual = fieldValue(record, spec.field);
    if (!compare(actual, spec.op, spec.value)) {
      continue;
    }
    hits.push(record);
  }
  return hits;
}

function runQuery(store, args) {
  const parsed = parseFilter(args);
  if (parsed.status !== "OK") {
    return parsed.status;
  }
  const hits = select(store, parsed.spec);
  if (hits.length === 0) {
    return "NONE";
  }
  const ids = [];
  for (const record of hits) {
    ids.push(record.id);
  }
  return ids.join(" ");
}

function scanRange(store, field, low, high) {
  const picked = [];
  for (const record of store.records()) {
    const actual = fieldValue(record, field);
    if (actual < low) {
      continue;
    }
    if (actual > high) {
      continue;
    }
    picked.push(record);
  }
  return picked;
}

function countByPlan(store, plan) {
  let total = 0;
  for (const record of store.records()) {
    if (plan === "*" || record.plan === plan) {
      total += 1;
    }
  }
  return total;
}

module.exports = { parseFilter, select, runQuery, scanRange, countByPlan };
