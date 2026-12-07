"use strict";

const { FACTOR_MAX, FACTOR_MIN, OFFSET_ABS, VALUE_MAX } = require("./parser");
const { scaledDiv } = require("./ranking");

const FACTOR_LOW = FACTOR_MIN;
const FACTOR_HIGH = FACTOR_MAX;

function checkUnitArgs(factor, offset) {
  if (factor === null || offset === null) {
    return "ERR ARG";
  }
  if (factor < FACTOR_LOW || factor > FACTOR_HIGH) {
    return "ERR RANGE";
  }
  if (offset < -OFFSET_ABS || offset > OFFSET_ABS) {
    return "ERR RANGE";
  }
  return null;
}

function defineUnit(store, name, dim, factor, offset) {
  const bad = checkUnitArgs(factor, offset);
  if (bad !== null) {
    return bad;
  }
  if (store.exists(name)) {
    return "ERR DUPLICATE";
  }
  store.insert(name, dim, factor, offset, false);
  return "OK DEFINED " + name;
}

function removeUnit(store, name) {
  if (!store.exists(name)) {
    return "ERR UNKNOWN_UNIT";
  }
  if (store.isBuiltin(name)) {
    return "ERR BUILTIN";
  }
  store.delete(name);
  return "OK REMOVED " + name;
}

function convertValue(store, value, src, dst) {
  if (value === null) {
    return { out: null, err: "ERR ARG" };
  }
  if (value > VALUE_MAX || value < -VALUE_MAX) {
    return { out: null, err: "ERR RANGE" };
  }
  const a = store.get(src);
  const b = store.get(dst);
  if (a === null || b === null) {
    return { out: null, err: "ERR UNKNOWN_UNIT" };
  }
  if (a.dim !== b.dim) {
    return { out: null, err: "ERR DIM_MISMATCH" };
  }
  const base = a.factor * value + a.offset;
  const delta = base - b.offset;
  const out = scaledDiv(delta, b.factor);
  if (out === null) {
    return { out: null, err: "ERR RANGE" };
  }
  return { out: out, err: null };
}

function batchValues(store, src, dst, values) {
  if (values.length === 0) {
    return { results: null, err: "ERR EMPTY_BATCH" };
  }
  const results = [];
  for (const value of values) {
    const step = convertValue(store, value, src, dst);
    if (step.err !== null) {
      return { results: null, err: step.err };
    }
    results.push(step.out);
  }
  return { results: results, err: null };
}

module.exports = { checkUnitArgs, defineUnit, removeUnit, convertValue, batchValues };
