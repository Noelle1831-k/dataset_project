"use strict";

const { toInt, validNumField } = require("./parser");
const { fieldValue } = require("./store");

function rankKey(record, field, direction) {
  const value = fieldValue(record, field);
  if (direction < 0) {
    return [-value, record.id];
  }
  return [value, record.id];
}

function compareKeys(a, b) {
  if (a[0] !== b[0]) {
    return a[0] - b[0];
  }
  if (a[1] < b[1]) {
    return -1;
  }
  if (a[1] > b[1]) {
    return 1;
  }
  return 0;
}

function order(records, field, direction) {
  const keyed = [];
  for (const record of records) {
    keyed.push({ key: rankKey(record, field, direction), record: record });
  }
  keyed.sort((left, right) => compareKeys(left.key, right.key));
  const out = [];
  for (const item of keyed) {
    out.push(item.record);
  }
  return out;
}

function clamp(limit, size) {
  if (limit > size) {
    return size;
  }
  if (limit < 0) {
    return 0;
  }
  return limit;
}

function topK(store, k, field) {
  const pool = store.records();
  if (pool.length === 0) {
    return [];
  }
  const ranked = order(pool, field, -1);
  const limit = clamp(k, ranked.length);
  return ranked.slice(0, limit);
}

function runRank(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const k = toInt(args[0]);
  const field = args[1];
  if (k === null) {
    return "ERR ARGS";
  }
  if (k < 0) {
    return "ERR RANGE";
  }
  if (!validNumField(field)) {
    return "ERR FIELD";
  }
  const picked = topK(store, k, field);
  if (picked.length === 0) {
    return "NONE";
  }
  const lines = [];
  for (const record of picked) {
    lines.push(record.id + " " + String(fieldValue(record, field)));
  }
  return lines.join("\n");
}

function bottomK(store, k, field) {
  const ranked = order(store.records(), field, 1);
  const limit = clamp(k, ranked.length);
  return ranked.slice(0, limit);
}

module.exports = { rankKey, compareKeys, order, topK, runRank, bottomK };
