"use strict";

const { parseBounded, validId, validKind, validName } = require("./parser");
const { createItem } = require("./store");

function add(store, history, args) {
  if (args.length !== 4) {
    return ["ERR ARGS"];
  }
  const id = args[0];
  const kind = args[1];
  const riskToken = args[2];
  const name = args[3];
  if (!validId(id)) {
    return ["ERR BAD_ID"];
  }
  if (!validKind(kind)) {
    return ["ERR BAD_KIND"];
  }
  const risk = parseBounded(riskToken, 0, 100);
  if (risk === null) {
    return ["ERR BAD_RISK"];
  }
  if (!validName(name)) {
    return ["ERR BAD_NAME"];
  }
  if (store.get(id) !== undefined) {
    return ["ERR DUPLICATE"];
  }
  store.insert(createItem(id, kind, risk, name));
  history.push("ADD", id);
  return ["OK ADD " + id];
}

function observe(store, history, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const id = args[0];
  const deltaToken = args[1];
  if (!validId(id)) {
    return ["ERR BAD_ID"];
  }
  const delta = parseBounded(deltaToken, -50, 50);
  if (delta === null) {
    return ["ERR BAD_DELTA"];
  }
  const item = store.get(id);
  if (item === undefined) {
    return ["ERR NOENT"];
  }
  if (item.status !== "open") {
    return ["ERR BADSTATE"];
  }
  history.push("OBSERVE", { id: id, risk: item.risk, obs: item.obs, status: item.status });
  item.obs += 1;
  item.risk += delta;
  if (item.risk < 0) {
    item.risk = 0;
  } else if (item.risk > 100) {
    item.risk = 100;
  }
  if (item.risk >= 90) {
    item.status = "quarantined";
    return ["OK OBSERVE " + id + " quarantine"];
  }
  return ["OK OBSERVE " + id + " " + item.risk];
}

function quarantine(store, history, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const id = args[0];
  if (!validId(id)) {
    return ["ERR BAD_ID"];
  }
  const item = store.get(id);
  if (item === undefined) {
    return ["ERR NOENT"];
  }
  if (item.status !== "open") {
    return ["ERR BADSTATE"];
  }
  history.push("QUARANTINE", { id: id, status: item.status });
  item.status = "quarantined";
  return ["OK QUARANTINE " + id];
}

function purge(store, history, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const threshold = parseBounded(args[0], 0, 100);
  if (threshold === null) {
    return ["ERR BAD_THRESHOLD"];
  }
  const touched = [];
  const keys = store.orderedIds();
  for (let i = 0; i < keys.length; i += 1) {
    const item = store.items[keys[i]];
    if (item.status !== "removed" && item.risk >= threshold) {
      touched.push({ id: item.id, status: item.status });
    }
  }
  if (touched.length > 0) {
    history.push("PURGE", touched);
    for (let i = 0; i < touched.length; i += 1) {
      store.items[touched[i].id].status = "removed";
    }
  }
  return ["OK PURGE " + touched.length];
}

module.exports = { add, observe, quarantine, purge };
