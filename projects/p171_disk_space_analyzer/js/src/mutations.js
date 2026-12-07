"use strict";

function opAdd(store, hist, name, size, folder) {
  if (store.isFull()) {
    return "ERR LIMIT";
  }
  if (store.hasKey(name, folder)) {
    return "ERR DUPLICATE";
  }
  const entry = store.create(name, size, folder);
  hist.push(["ADD", entry.eid, entry.name, entry.size, entry.folder]);
  return "OK " + entry.eid;
}

function opUpdate(store, hist, eid, size) {
  const entry = store.get(eid);
  if (!entry) {
    return "ERR NOTFOUND";
  }
  const previous = entry.size;
  store.setSize(eid, size);
  hist.push(["UPD", eid, previous]);
  return "OK " + eid + " " + size;
}

function opDelete(store, hist, eid) {
  const entry = store.get(eid);
  if (!entry) {
    return "ERR NOTFOUND";
  }
  const name = entry.name;
  const size = entry.size;
  const folder = entry.folder;
  store.remove(eid);
  hist.push(["DEL", eid, name, size, folder]);
  return "OK " + eid;
}

module.exports = { opAdd, opUpdate, opDelete };
