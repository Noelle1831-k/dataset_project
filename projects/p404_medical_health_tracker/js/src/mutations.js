"use strict";

const { parseInteger, parseDate, parseBounded, fieldName } = require("./parser");
const { Record } = require("./store");
const history = require("./history");

function cmdAdd(state, args) {
  if (args.length !== 6) {
    return "ERR ARG";
  }
  const id = parseBounded(args[0], 1, 1000000000);
  const date = parseDate(args[1]);
  const steps = parseBounded(args[2], 0, 100000);
  const sleep = parseBounded(args[3], 0, 1440);
  const calories = parseBounded(args[4], 0, 10000);
  const stress = parseBounded(args[5], 1, 10);
  if (id === null) {
    return "ERR ARG";
  }
  if (date === null) {
    return "ERR DATE";
  }
  if (steps === null || sleep === null || calories === null || stress === null) {
    return "ERR DOMAIN";
  }
  if (state.contains(id)) {
    return "ERR DUP";
  }
  const record = new Record(id, date, steps, sleep, calories, stress);
  state.put(record);
  history.push(state, { kind: "add", id });
  return "OK ADD " + id;
}

function cmdUpdate(state, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const id = parseInteger(args[0]);
  if (id === null || id < 1) {
    return "ERR ARG";
  }
  const field = fieldName(args[1]);
  if (field === null) {
    return "ERR ARG";
  }
  const value = parseInteger(args[2]);
  if (value === null) {
    return "ERR ARG";
  }
  let low = 0;
  let high = 100000;
  if (field === "sleep") {
    high = 1440;
  } else if (field === "calories") {
    high = 10000;
  } else if (field === "stress") {
    low = 1;
    high = 10;
  }
  if (value < low || value > high) {
    return "ERR DOMAIN";
  }
  const record = state.get(id);
  if (record === undefined) {
    return "ERR NOT_FOUND";
  }
  const old = record[field];
  record[field] = value;
  history.push(state, { kind: "update", id, field, old });
  return "OK UPDATE " + id + " " + field + " " + value;
}

function cmdDel(state, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const id = parseInteger(args[0]);
  if (id === null || id < 1) {
    return "ERR ARG";
  }
  const record = state.get(id);
  if (record === undefined) {
    return "ERR NOT_FOUND";
  }
  const saved = record.copy();
  state.remove(id);
  history.push(state, { kind: "del", record: saved });
  return "OK DEL " + id;
}

module.exports = { cmdAdd, cmdUpdate, cmdDel };
