"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function applySource(store, sid, category, targetText) {
  if (!parser.validId(sid)) {
    return "ERR ID";
  }
  if (!parser.validCategory(category)) {
    return "ERR CAT";
  }
  const target = parser.parseNonNegative(targetText);
  if (target === null) {
    return "ERR RANGE";
  }
  const existing = store.get(sid);
  if (existing !== null) {
    store.push({
      kind: "update",
      op: "SOURCE",
      id: sid,
      category: existing.category,
      target: existing.target,
    });
    existing.category = category;
    existing.target = target;
    return null;
  }
  if (store.size() >= storeModule.MAX_SOURCES) {
    return "ERR STATE";
  }
  store.create(sid, category);
  store.get(sid).target = target;
  store.push({ kind: "create", op: "SOURCE", id: sid });
  return null;
}

function applyTarget(store, sid, targetText) {
  if (!parser.validId(sid)) {
    return "ERR ID";
  }
  const target = parser.parseNonNegative(targetText);
  if (target === null) {
    return "ERR RANGE";
  }
  const source = store.get(sid);
  if (source === null) {
    return "ERR MISS";
  }
  store.push({ kind: "target", op: "TARGET", id: sid, target: source.target });
  source.target = target;
  return null;
}

function applyBook(store, sid, amountText) {
  if (!parser.validId(sid)) {
    return "ERR ID";
  }
  const amount = parser.parsePositive(amountText);
  if (amount === null) {
    return "ERR RANGE";
  }
  const source = store.get(sid);
  if (source === null) {
    return "ERR MISS";
  }
  if (source.total + amount > parser.MAX_MAGNITUDE) {
    return "ERR RANGE";
  }
  store.push({ kind: "book", op: "BOOK", id: sid, amount: amount, count: 1 });
  source.total += amount;
  source.count += 1;
  return null;
}

function applyUnbook(store, sid, amountText) {
  if (!parser.validId(sid)) {
    return "ERR ID";
  }
  const amount = parser.parsePositive(amountText);
  if (amount === null) {
    return "ERR RANGE";
  }
  const source = store.get(sid);
  if (source === null) {
    return "ERR MISS";
  }
  if (amount > source.total) {
    return "ERR STATE";
  }
  const delta = source.count > 0 ? 1 : 0;
  store.push({ kind: "unbook", op: "UNBOOK", id: sid, amount: amount, count: delta });
  source.total -= amount;
  source.count -= delta;
  return null;
}

module.exports = { applySource, applyTarget, applyBook, applyUnbook };
