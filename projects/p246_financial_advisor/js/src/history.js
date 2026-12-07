"use strict";

// Undo/rollback stack: pop the newest record and replay its inverse state.

function undoAddClient(store, entry) {
  const cid = entry.cid;
  const client = store.find(cid);
  if (client !== null) {
    store.clients = store.clients.filter((c) => c.cid !== cid);
    store.byId.delete(cid);
  }
  return entry.kind;
}

function undoAdvise(store, entry) {
  const client = store.find(entry.cid);
  if (client !== null) {
    client.alloc = [...entry.beforeAlloc];
    client.score = entry.beforeScore;
  }
  return entry.kind;
}

function undoDelete(store, entry) {
  const client = store.find(entry.cid);
  if (client !== null) {
    client.active = entry.beforeActive;
  }
  return entry.kind;
}

function undoStep(store, entry) {
  store.tick = entry.beforeTick;
  store.wealth = entry.beforeWealth;
  const caps = entry.caps || [];
  let i = 0;
  while (i < caps.length) {
    const cid = caps[i][0];
    const cap = caps[i][1];
    const client = store.find(cid);
    if (client !== null) {
      client.capital = cap;
    }
    i += 1;
  }
  return entry.kind;
}

function recordUndo(store) {
  const entry = store.popHistory();
  if (entry === null) {
    return null;
  }
  const kind = entry.kind;
  if (kind === "ADDCLIENT") {
    return undoAddClient(store, entry);
  }
  if (kind === "ADVISE") {
    return undoAdvise(store, entry);
  }
  if (kind === "DELCLIENT") {
    return undoDelete(store, entry);
  }
  if (kind === "STEP") {
    return undoStep(store, entry);
  }
  return null;
}

function historyDepth(store) {
  return store.history.length;
}

module.exports = { recordUndo, historyDepth };
