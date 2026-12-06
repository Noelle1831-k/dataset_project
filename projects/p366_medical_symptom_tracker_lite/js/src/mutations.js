"use strict";

// State transitions: add, update and delete with invariant checks.

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

const ID_MIN = 1;
const ID_MAX = 1000000;
const DAY_MIN = 0;
const DAY_MAX = 999;
const SEV_MIN = 1;
const SEV_MAX = 10;
const DUR_MIN = 1;
const DUR_MAX = 1440;

function fieldErrors(toks, sevIndex) {
  const severity = parser.parseRange(toks[sevIndex], SEV_MIN, SEV_MAX);
  if (severity === null) {
    return { severity: null, duration: null, error: "ERR BAD_SEVERITY" };
  }
  const duration = parser.parseRange(toks[sevIndex + 1], DUR_MIN, DUR_MAX);
  if (duration === null) {
    return { severity: null, duration: null, error: "ERR BAD_DURATION" };
  }
  return { severity, duration, error: null };
}

function findId(toks, index) {
  const value = parser.parseRange(toks[index], ID_MIN, ID_MAX);
  if (value === null) {
    return { value: null, error: "ERR BAD_ID" };
  }
  return { value, error: null };
}

function handleAdd(ctx, toks) {
  const ident = findId(toks, 1);
  if (ident.error !== null) {
    return [ident.error];
  }
  const day = parser.parseRange(toks[2], DAY_MIN, DAY_MAX);
  if (day === null) {
    return ["ERR BAD_DAY"];
  }
  if (!parser.isSymptom(toks[3])) {
    return ["ERR BAD_SYMPTOM"];
  }
  const fields = fieldErrors(toks, 4);
  if (fields.error !== null) {
    return [fields.error];
  }
  if (store.byId(ctx.store, ident.value) !== null) {
    return ["ERR DUP_ID"];
  }
  const item = store.makeRecord(
    ident.value, day, toks[3], fields.severity, fields.duration
  );
  if (!store.appendRecord(ctx.store, item)) {
    return ["ERR CAPACITY"];
  }
  history.record(ctx.history, ident.value, null);
  return ["OK " + String(ident.value)];
}

function handleUpdate(ctx, toks) {
  const ident = findId(toks, 1);
  if (ident.error !== null) {
    return [ident.error];
  }
  const fields = fieldErrors(toks, 2);
  if (fields.error !== null) {
    return [fields.error];
  }
  const item = store.byId(ctx.store, ident.value);
  if (item === null) {
    return ["ERR NOT_FOUND"];
  }
  history.record(ctx.history, ident.value, Object.assign({}, item));
  item.severity = fields.severity;
  item.duration = fields.duration;
  return ["OK " + String(ident.value)];
}

function handleDel(ctx, toks) {
  const ident = findId(toks, 1);
  if (ident.error !== null) {
    return [ident.error];
  }
  const index = store.findIndex(ctx.store, ident.value);
  if (index < 0) {
    return ["ERR NOT_FOUND"];
  }
  const item = ctx.store.records[index];
  history.record(ctx.history, ident.value, Object.assign({}, item));
  store.removeAt(ctx.store, index);
  return ["OK " + String(ident.value)];
}

module.exports = { fieldErrors, findId, handleAdd, handleUpdate, handleDel };
