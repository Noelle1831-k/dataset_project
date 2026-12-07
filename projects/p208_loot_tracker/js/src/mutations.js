"use strict";

const { parseFields, parseIntStrict, isToken, inRange } = require("./parser");
const { Item, MAX_QTY, MAX_VALUE, MAX_EXPIRES } = require("./store");

function buildItem(itemId, name, cat, qty, value, expires) {
  if (!inRange(itemId, 1, 999999)) {
    return null;
  }
  if (!isToken(name) || !isToken(cat)) {
    return null;
  }
  if (!inRange(qty, 0, MAX_QTY)) {
    return null;
  }
  if (!inRange(value, 0, MAX_VALUE)) {
    return null;
  }
  if (!inRange(expires, 0, MAX_EXPIRES)) {
    return null;
  }
  return new Item(itemId, name, cat, qty, value, expires);
}

function addItem(store, tokens) {
  if (tokens.length !== 6) {
    return { err: "ARG", out: [], entry: null };
  }
  const itemId = parseIntStrict(tokens[0]);
  if (itemId === null) {
    return { err: "ARG", out: [], entry: null };
  }
  const nums = parseFields(tokens.slice(3), 3);
  if (nums === null) {
    return { err: "ARG", out: [], entry: null };
  }
  const item = buildItem(itemId, tokens[1], tokens[2], nums[0], nums[1], nums[2]);
  if (item === null) {
    return { err: "ARG", out: [], entry: null };
  }
  if (store.has(itemId)) {
    return { err: "DUP_ID", out: [], entry: null };
  }
  if (store.atCapacity()) {
    return { err: "ARG", out: [], entry: null };
  }
  store.put(item);
  return {
    err: null,
    out: ["OK ADD " + itemId + " " + item.total()],
    entry: { kind: "ADD", id: itemId }
  };
}

function updateItem(store, tokens) {
  const nums = parseFields(tokens, 4);
  if (nums === null) {
    return { err: "ARG", out: [], entry: null };
  }
  const current = store.get(nums[0]);
  if (current === undefined) {
    return { err: "NO_ID", out: [], entry: null };
  }
  if (!inRange(nums[1], 0, MAX_QTY)) {
    return { err: "ARG", out: [], entry: null };
  }
  if (!inRange(nums[2], 0, MAX_VALUE)) {
    return { err: "ARG", out: [], entry: null };
  }
  if (!inRange(nums[3], 0, MAX_EXPIRES)) {
    return { err: "ARG", out: [], entry: null };
  }
  const before = current.copy();
  current.qty = nums[1];
  current.value = nums[2];
  current.expires = nums[3];
  store.revision += 1;
  return {
    err: null,
    out: ["OK UPDATE " + nums[0] + " " + current.total()],
    entry: { kind: "UPDATE", before: before }
  };
}

function removeItem(store, tokens) {
  if (tokens.length !== 1) {
    return { err: "ARG", out: [], entry: null };
  }
  const itemId = parseIntStrict(tokens[0]);
  if (itemId === null) {
    return { err: "ARG", out: [], entry: null };
  }
  const current = store.get(itemId);
  if (current === undefined) {
    return { err: "NO_ID", out: [], entry: null };
  }
  store.drop(itemId);
  return {
    err: null,
    out: ["OK REMOVE " + itemId],
    entry: { kind: "REMOVE", item: current.copy() }
  };
}

function tick(store, tokens) {
  if (tokens.length !== 1) {
    return { err: "ARG", out: [], entry: null };
  }
  const steps = parseIntStrict(tokens[0]);
  if (steps === null || !inRange(steps, 1, 10000)) {
    return { err: "ARG", out: [], entry: null };
  }
  const touched = [];
  const expiredIds = [];
  const keys = store.ids();
  for (let i = 0; i < keys.length; i += 1) {
    const item = store.get(keys[i]);
    const before = item.expires;
    touched.push([keys[i], before]);
    if (before === 0) {
      continue;
    }
    item.expires = before <= steps ? 0 : before - steps;
    if (item.expires === 0) {
      expiredIds.push(keys[i]);
    }
  }
  store.revision += 1;
  const out = ["OK TICK " + steps + " " + expiredIds.length];
  for (let i = 0; i < expiredIds.length; i += 1) {
    out.push("EXPIRE " + expiredIds[i]);
  }
  const warnings = [];
  for (let i = 0; i < keys.length; i += 1) {
    const item = store.get(keys[i]);
    if (item.expires > 0 && item.expires <= 3) {
      warnings.push([item.expires, keys[i]]);
    }
  }
  warnings.sort((a, b) => (a[0] === b[0] ? a[1] - b[1] : a[0] - b[0]));
  for (let i = 0; i < warnings.length; i += 1) {
    out.push("WARN " + warnings[i][1] + " " + warnings[i][0]);
  }
  return { err: null, out: out, entry: { kind: "TICK", touched: touched } };
}

module.exports = { buildItem, addItem, updateItem, removeItem, tick };
