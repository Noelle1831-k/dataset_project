"use strict";

const { CAPACITY } = require("./store");

function applyAdd(store, history, mode, src, dst, dist, dur) {
  if (store.size() >= CAPACITY) {
    return ["ERR CAPACITY"];
  }
  const leg = store.alloc(mode, src, dst, dist, dur);
  history.recordAdd(leg);
  return ["OK " + leg.legId];
}

function applyUpdate(store, history, legId, dist, dur) {
  const leg = store.find(legId);
  if (leg === null) {
    return ["ERR NOT_FOUND"];
  }
  history.recordUpdate(leg);
  leg.dist = dist;
  leg.dur = dur;
  return ["OK " + legId];
}

function applyDelete(store, history, legId) {
  const leg = store.find(legId);
  if (leg === null) {
    return ["ERR NOT_FOUND"];
  }
  history.recordDelete(leg);
  store.drop(legId);
  return ["OK " + legId];
}

module.exports = { applyAdd, applyUpdate, applyDelete };
