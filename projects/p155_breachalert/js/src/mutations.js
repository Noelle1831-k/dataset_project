"use strict";

const { Item } = require("./store");

function doAdd(store, history, iid, sev, risk, asset, state) {
  if (store.find(iid) >= 0) {
    return "ERR DUP";
  }
  const code = store.insert(new Item(iid, sev, risk, asset, state));
  if (code !== null) {
    return code;
  }
  history.record(false, null, iid);
  return "OK ADD " + iid;
}

function doUpdate(store, history, iid, sev, risk, state) {
  const idx = store.find(iid);
  if (idx < 0) {
    return "ERR NOTFOUND";
  }
  const old = store.items[idx];
  history.record(true, old, iid);
  old.sev = sev;
  old.risk = risk;
  old.state = state;
  return "OK UPDATE " + iid;
}

function doDelete(store, history, iid) {
  const idx = store.find(iid);
  if (idx < 0) {
    return "ERR NOTFOUND";
  }
  const old = store.removeAt(idx);
  history.record(true, old, iid);
  return "OK DEL " + iid;
}

module.exports = { doAdd, doUpdate, doDelete };
