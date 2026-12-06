"use strict";

const { HISTORY_CAP } = require("./store");

function record(store, entry) {
  store.history.push(entry);
  if (store.history.length > HISTORY_CAP) {
    store.history.shift();
  }
}

function undo(store) {
  if (store.history.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const entry = store.history.pop();
  const kind = entry[0];
  if (kind === "addplace") {
    store.removePlace(entry[1]);
  } else if (kind === "addroute") {
    store.routes.delete(entry[1]);
  } else if (kind === "delplace") {
    store.addPlace(entry[1]);
    for (const route of entry[2]) {
      store.routes.set(route.rid, route);
    }
  } else if (kind === "mark") {
    const place = store.getPlace(entry[1]);
    if (place !== undefined) {
      place.landmark = entry[2];
    }
  } else if (kind === "contact") {
    const place = store.getPlace(entry[1]);
    if (place !== undefined) {
      place.contact = entry[2];
    }
  } else {
    return "ERR EMPTY_HISTORY";
  }
  return "OK UNDO " + kind;
}

module.exports = { record, undo };
