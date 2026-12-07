"use strict";

const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");

function cmdAdd(store, hist, args) {
  if (args.length !== 5) {
    return "ERR ARG";
  }
  const id = args[0];
  const modules = parser.parseNonneg(args[1]);
  const loc = parser.parseNonneg(args[2]);
  const complexity = parser.parsePositive(args[3]);
  const team = parser.parsePositive(args[4]);
  if (!parser.validId(id)) {
    return "ERR ARG";
  }
  if (!parser.inRange(modules, 0, 10000) ||
      !parser.inRange(loc, 0, 100000000) ||
      !parser.inRange(complexity, 1, 100) ||
      !parser.inRange(team, 1, 256)) {
    return "ERR ARG";
  }
  const item = storeModule.addItem(store, id, modules, loc, complexity, team);
  if (item === null) {
    return "ERR EXISTS";
  }
  historyModule.record(hist, "ADD", id);
  return "OK ADD " + id;
}

function cmdSet(store, hist, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const [id, fieldName, rawValue] = args;
  const index = parser.fieldIndex(fieldName);
  const value = parser.parseNonneg(rawValue);
  if (!parser.validId(id) || index < 0) {
    return "ERR ARG";
  }
  const bounds = parser.fieldBounds(index);
  if (!parser.inRange(value, bounds[0], bounds[1])) {
    return "ERR ARG";
  }
  const item = storeModule.findItem(store, id);
  if (item === undefined) {
    return "ERR NOT_FOUND";
  }
  const oldValue = storeModule.fieldValue(item, index);
  storeModule.setField(item, index, value);
  historyModule.record(hist, "SET", id, index, oldValue);
  return "OK SET " + id;
}

function cmdDel(store, hist, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const id = args[0];
  if (!parser.validId(id)) {
    return "ERR ARG";
  }
  const item = storeModule.removeItem(store, id);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  historyModule.record(hist, "DEL", id, null, null, item.snapshot());
  return "OK DEL " + id;
}

module.exports = { cmdAdd, cmdSet, cmdDel };
