"use strict";

const { parseIntToken, validId, validLine, validMode } = require("./parser");
const { makeVehicle } = require("./store");

function parseAddFields(args) {
  const capacity = parseIntToken(args[3], 400);
  const xpos = parseIntToken(args[4], 10000);
  const ypos = parseIntToken(args[5], 10000);
  const fare = parseIntToken(args[6], 50000);
  if (capacity === null || capacity < 1) {
    return null;
  }
  if (xpos === null || ypos === null || fare === null) {
    return null;
  }
  return { capacity, xpos, ypos, fare };
}

function addVehicle(store, history, args) {
  if (args.length !== 7) {
    return "ERR SYNTAX";
  }
  const identifier = args[0];
  if (!validId(identifier)) {
    return "ERR ID";
  }
  if (!validMode(args[1])) {
    return "ERR MODE";
  }
  if (!validLine(args[2])) {
    return "ERR LINE";
  }
  const fields = parseAddFields(args);
  if (fields === null) {
    return "ERR ARG";
  }
  if (store.contains(identifier)) {
    return "ERR DUP_ID";
  }
  if (store.isFull()) {
    return "ERR CAPACITY";
  }
  const vehicle = makeVehicle(identifier, args[1], args[2], fields.capacity,
    fields.xpos, fields.ypos, fields.fare);
  store.add(vehicle);
  history.record("ADD", vehicle);
  return "OK ADD " + identifier;
}

function parseUpdateFields(args) {
  const capacity = parseIntToken(args[1], 400);
  const xpos = parseIntToken(args[2], 10000);
  const ypos = parseIntToken(args[3], 10000);
  const fare = parseIntToken(args[4], 50000);
  if (capacity === null || capacity < 1) {
    return null;
  }
  if (xpos === null || ypos === null || fare === null) {
    return null;
  }
  return { capacity, xpos, ypos, fare };
}

function updateVehicle(store, history, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const identifier = args[0];
  if (!validId(identifier)) {
    return "ERR ID";
  }
  const fields = parseUpdateFields(args);
  if (fields === null) {
    return "ERR ARG";
  }
  const current = store.get(identifier);
  if (current === undefined) {
    return "ERR NOT_FOUND";
  }
  const previous = { ...current };
  current.capacity = fields.capacity;
  current.x = fields.xpos;
  current.y = fields.ypos;
  current.fare = fields.fare;
  store.replace(current);
  history.record("UPDATE", previous);
  return "OK UPDATE " + identifier;
}

function deleteVehicle(store, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const identifier = args[0];
  if (!validId(identifier)) {
    return "ERR ID";
  }
  const removed = store.remove(identifier);
  if (removed === null) {
    return "ERR NOT_FOUND";
  }
  history.record("DEL", removed);
  return "OK DEL " + identifier;
}

module.exports = { addVehicle, updateVehicle, deleteVehicle };
