"use strict";

// Undo stack holding inverse snapshots for every accepted mutation.

const store = require("./store");

const MAX_HISTORY = store.MAX_HISTORY;

function createHistory() {
  return { entries: [], capacity: MAX_HISTORY };
}

function record(hist, id, prior) {
  hist.entries.push({ id, prior });
  if (hist.entries.length > hist.capacity) {
    hist.entries.shift();
  }
}

function depth(hist) {
  return hist.entries.length;
}

function restore(ctx, prior, id) {
  if (prior === null) {
    const index = store.findIndex(ctx.store, id);
    if (index < 0) {
      return false;
    }
    store.removeAt(ctx.store, index);
    return true;
  }
  const current = store.byId(ctx.store, id);
  if (current !== null) {
    current.day = prior.day;
    current.symptom = prior.symptom;
    current.severity = prior.severity;
    current.duration = prior.duration;
    return true;
  }
  const fresh = store.makeRecord(
    prior.id, prior.day, prior.symptom, prior.severity, prior.duration
  );
  return store.appendRecord(ctx.store, fresh);
}

function undo(ctx) {
  const hist = ctx.history;
  if (hist.entries.length === 0) {
    return ["ERR EMPTY_HISTORY"];
  }
  const top = hist.entries[hist.entries.length - 1];
  if (!restore(ctx, top.prior, top.id)) {
    return ["ERR CAPACITY"];
  }
  hist.entries.pop();
  return ["OK " + String(hist.entries.length)];
}

module.exports = { createHistory, record, depth, restore, undo };
