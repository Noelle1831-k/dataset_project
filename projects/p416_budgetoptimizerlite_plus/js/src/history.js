"use strict";

const MAX_HISTORY = 4096;

function pushAdd(store, ent) {
  if (store.history.length >= MAX_HISTORY) {
    return false;
  }
  store.history.push({ op: "ADD", ent: ent.clone(), cat: "", old: 0, had: 0 });
  return true;
}

function pushUpdate(store, before) {
  if (store.history.length >= MAX_HISTORY) {
    return false;
  }
  store.history.push({ op: "UPDATE", ent: before.clone(), cat: "", old: 0, had: 0 });
  return true;
}

function pushDel(store, before) {
  if (store.history.length >= MAX_HISTORY) {
    return false;
  }
  store.history.push({ op: "DEL", ent: before.clone(), cat: "", old: 0, had: 0 });
  return true;
}

function pushLimit(store, cat, old, had) {
  if (store.history.length >= MAX_HISTORY) {
    return false;
  }
  store.history.push({ op: "LIMIT", ent: null, cat: cat, old: old, had: had ? 1 : 0 });
  return true;
}

function depth(store) {
  return store.history.length;
}

function undo(store, n) {
  let applied = 0;
  while (applied < n && store.history.length > 0) {
    const rec = store.history.pop();
    if (rec.op === "ADD") {
      store.items.delete(rec.ent.eid);
    } else if (rec.op === "UPDATE") {
      store.items.set(rec.ent.eid, rec.ent);
    } else if (rec.op === "DEL") {
      store.items.set(rec.ent.eid, rec.ent);
    } else if (rec.op === "LIMIT") {
      if (rec.had) {
        store.limits.set(rec.cat, rec.old);
      } else {
        store.limits.delete(rec.cat);
      }
    }
    applied += 1;
  }
  return applied;
}

module.exports = { MAX_HISTORY, pushAdd, pushUpdate, pushDel, pushLimit, depth, undo };
