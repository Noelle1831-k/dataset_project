"use strict";

const { ProtocolError, allowedKeys, decodeInt, fieldToken } = require("./lexer");

const LIMITS = Object.freeze({
  qtyMin: 1,
  qtyMax: 999,
  centsMax: 99999,
  priorityMax: 100,
});
const ADD_KEYS = ["id", "name", "cat", "qty", "cents", "priority"];
const UPDATE_KEYS = ["id", "qty", "cents", "priority"];

function bounded(value, low, high, fallback) {
  const actual = value === undefined ? fallback : value;
  if (!Number.isInteger(actual) || actual < low || actual > high) {
    throw new ProtocolError("ARG");
  }
  return actual;
}

function requireFields(pairs, names) {
  for (const key of names) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ProtocolError("ARG");
    }
  }
}

function buildItem(pairs) {
  allowedKeys(pairs, ADD_KEYS);
  requireFields(pairs, ADD_KEYS);
  const id = fieldToken(pairs, "id");
  const name = fieldToken(pairs, "name");
  const cat = fieldToken(pairs, "cat");
  if (id.length > 16 || name.length > 20 || cat.length > 16) {
    throw new ProtocolError("ARG");
  }
  const qty = bounded(decodeInt(pairs, "qty"), LIMITS.qtyMin, LIMITS.qtyMax);
  const cents = bounded(decodeInt(pairs, "cents"), 0, LIMITS.centsMax);
  const priority = bounded(decodeInt(pairs, "priority"), 0, LIMITS.priorityMax);
  return { id, name, cat, qty, cents, priority };
}

function updateItem(item, pairs) {
  allowedKeys(pairs, UPDATE_KEYS);
  if (!Object.prototype.hasOwnProperty.call(pairs, "id")) {
    throw new ProtocolError("ARG");
  }
  if (Object.keys(pairs).length === 1) {
    throw new ProtocolError("ARG");
  }
  return {
    id: item.id,
    name: item.name,
    cat: item.cat,
    qty: bounded(decodeInt(pairs, "qty"), LIMITS.qtyMin, LIMITS.qtyMax, item.qty),
    cents: bounded(decodeInt(pairs, "cents"), 0, LIMITS.centsMax, item.cents),
    priority: bounded(
      decodeInt(pairs, "priority"),
      0,
      LIMITS.priorityMax,
      item.priority
    ),
  };
}

function spendOf(item) {
  return item.qty * item.cents;
}

function valueOf(item) {
  return item.qty * item.priority;
}

function efficiencyOf(item) {
  return Math.floor((valueOf(item) * 10000) / (spendOf(item) + 1));
}

function requireId(pairs) {
  return fieldToken(pairs, "id");
}

module.exports = {
  LIMITS,
  buildItem,
  updateItem,
  spendOf,
  valueOf,
  efficiencyOf,
  requireId,
};
