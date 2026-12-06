"use strict";

const { validId, validName, validKind, validField, isIntToken, parseIntStrict } = require("./parser");
const { Body } = require("./store");
const { recordAdd, recordUpdate, recordDel } = require("./history");

const MAX_CHAIN = 10000;

function intArg(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  return parseIntStrict(tok);
}

function parentGuard(store, bid, parent) {
  if (parent === "-") {
    return "";
  }
  if (!validId(parent)) {
    return "ERR BAD_PARENT";
  }
  if (!store.has(parent)) {
    return "ERR NOT_FOUND";
  }
  let cursor = parent;
  let steps = 0;
  while (cursor !== "-" && steps < MAX_CHAIN) {
    if (cursor === bid) {
      return "ERR CYCLE";
    }
    const current = store.get(cursor);
    if (current === null) {
      break;
    }
    cursor = current.parent;
    steps += 1;
  }
  return "";
}

function add(store, hist, args) {
  if (args.length !== 8) {
    return ["ERR SYNTAX"];
  }
  const [bid, name, kind, parent] = args;
  if (!validId(bid)) {
    return ["ERR BAD_ID"];
  }
  if (!validName(name)) {
    return ["ERR BAD_NAME"];
  }
  if (!validKind(kind)) {
    return ["ERR BAD_KIND"];
  }
  if (parent !== "-" && !validId(parent)) {
    return ["ERR BAD_PARENT"];
  }
  const numbers = [];
  for (let i = 4; i < 8; i += 1) {
    const value = intArg(args[i]);
    if (value === null) {
      return ["ERR BAD_VALUE"];
    }
    numbers.push(value);
  }
  const [orbit, radius, distance, discovered] = numbers;
  if (orbit < 1 || radius < 1 || distance < 0) {
    return ["ERR BAD_VALUE"];
  }
  if (store.has(bid)) {
    return ["ERR DUP_ID"];
  }
  const err = parentGuard(store, bid, parent);
  if (err) {
    return [err];
  }
  const body = new Body(bid, name, kind, parent, orbit, radius, distance, discovered);
  store.insert(body);
  recordAdd(hist, body);
  return ["OK ADD " + bid];
}

function update(store, hist, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const [bid, field, raw] = args;
  if (!validId(bid)) {
    return ["ERR BAD_ID"];
  }
  if (!validField(field)) {
    return ["ERR BAD_FIELD"];
  }
  const body = store.get(bid);
  if (body === null) {
    return ["ERR NOT_FOUND"];
  }
  if (field === "name") {
    if (!validName(raw)) {
      return ["ERR BAD_NAME"];
    }
    const old = body.name;
    body.setField(field, raw);
    recordUpdate(hist, body, field, old);
    return ["OK UPDATE " + bid + " name " + raw];
  }
  if (field === "kind") {
    if (!validKind(raw)) {
      return ["ERR BAD_KIND"];
    }
    const old = body.kind;
    body.setField(field, raw);
    recordUpdate(hist, body, field, old);
    return ["OK UPDATE " + bid + " kind " + raw];
  }
  if (field === "parent") {
    const old = body.parent;
    const err = parentGuard(store, bid, raw);
    if (err) {
      return [err];
    }
    body.setField(field, raw);
    recordUpdate(hist, body, field, old);
    return ["OK UPDATE " + bid + " parent " + raw];
  }
  const value = intArg(raw);
  if (value === null) {
    return ["ERR BAD_VALUE"];
  }
  if (field === "orbit_days" && value < 1) {
    return ["ERR BAD_VALUE"];
  }
  if (field === "radius_km" && value < 1) {
    return ["ERR BAD_VALUE"];
  }
  if (field === "distance_km" && value < 0) {
    return ["ERR BAD_VALUE"];
  }
  const old = body.rawField(field);
  body.setField(field, value);
  recordUpdate(hist, body, field, old);
  return ["OK UPDATE " + bid + " " + field + " " + String(value)];
}

function remove(store, hist, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const bid = args[0];
  if (!validId(bid)) {
    return ["ERR BAD_ID"];
  }
  const body = store.get(bid);
  if (body === null) {
    return ["ERR NOT_FOUND"];
  }
  if (store.hasChildren(bid)) {
    return ["ERR HAS_CHILDREN"];
  }
  recordDel(hist, body);
  store.remove(bid);
  return ["OK DEL " + bid];
}

module.exports = { add, update, del: remove };
