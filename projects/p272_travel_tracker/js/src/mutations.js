"use strict";

const parser = require("./parser");

function applyAdd(store, history, trip) {
  if (store.has(trip.id)) {
    return "ERR DUP";
  }
  store.add({ ...trip });
  history.push("ADD", trip);
  return null;
}

function applyUpdate(store, history, id, field, value) {
  const current = store.get(id);
  if (current === null) {
    return "ERR NOTFOUND";
  }
  history.push("RESTORE", current);
  const updated = { ...current };
  updated[field] = value;
  store.put(updated);
  return null;
}

function applyDelete(store, history, id) {
  const current = store.get(id);
  if (current === null) {
    return "ERR NOTFOUND";
  }
  history.push("RESTORE", current);
  store.remove(id);
  return null;
}

function routeUpdate(store, history, argv) {
  if (argv.length !== 3) {
    return "ERR SYNTAX";
  }
  const [id, field, token] = argv;
  if (!parser.FIELDS.includes(field)) {
    return "ERR ARG";
  }
  const checked = parser.validateField(field, token);
  if (checked.error !== null) {
    return checked.error;
  }
  return applyUpdate(store, history, id, field, checked.value);
}

function routeDelete(store, history, argv) {
  if (argv.length !== 1) {
    return "ERR SYNTAX";
  }
  if (!parser.validName(argv[0], 16)) {
    return "ERR NOTFOUND";
  }
  return applyDelete(store, history, argv[0]);
}

module.exports = { applyAdd, applyUpdate, applyDelete, routeUpdate, routeDelete };
